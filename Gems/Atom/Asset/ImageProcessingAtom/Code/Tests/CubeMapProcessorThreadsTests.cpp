/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/UnitTest/TestTypes.h>
#include <AzCore/std/containers/vector.h>
#include <AzCore/std/string/string.h>

#include <CCubeMapProcessor.h>
#include <Converters/Cubemap.h>
#include <Processing/PixelFormatInfo.h>
#include <Processing/ImageToProcess.h>
#include <Processing/ParallelChunks.h>
#include <Compressors/CTSquisher.h>
#include <Compressors/ASTCCompressor.h>
#include <Processing/ImageFlags.h>
#include <AzCore/Jobs/JobContext.h>
#include <AzCore/Jobs/JobManager.h>
#include <Compressors/CryTextureSquisher/CryTextureSquisher.h>
#include <Atom/ImageProcessing/ImageObject.h>

#include <cstring>

namespace UnitTest
{
    namespace
    {
        // Filters a seeded random cubemap with CCubeMapProcessor and returns every output texel of every face and mip.
        AZStd::vector<float> FilterRandomCubemap(int32 numThreads, int32 filterType, int32 faceSize, int32 mipCount)
        {
            using namespace ImageProcessingAtom;
            CCubeMapProcessor processor;
            processor.m_NumFilterThreads = numThreads;
            processor.Init(faceSize, faceSize, mipCount, 4);

            AZ::u64 state = 0xC0BE5EEDull;
            auto next = [&state]()
            {
                AZ::u64 z = (state += 0x9E3779B97F4A7C15ull);
                z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
                z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
                return z ^ (z >> 31);
            };

            AZStd::vector<AZStd::vector<float>> inputs;
            for (int32 face = 0; face < 6; ++face)
            {
                for (int32 mip = 0; mip < mipCount; ++mip)
                {
                    const int32 size = faceSize >> mip;
                    AZStd::vector<float>& texels = inputs.emplace_back(size * size * 4);
                    for (float& value : texels)
                    {
                        value = static_cast<float>(next() % 4096) / 1024.0f; // 0 to 4, exact in float
                    }
                    processor.SetInputFaceData(face, mip, CP_VAL_FLOAT32, 4, size * 4 * static_cast<int32>(sizeof(float)),
                        texels.data(), 1000000.0f, 1.0f, 1.0f);
                }
            }

            processor.InitiateFiltering(
                filterType == CP_FILTER_TYPE_COSINE ? 180.0f : 0.0f, // BaseFilterAngle
                1.0f,                 // InitialMipAngle
                2.0f,                 // MipAnglePerLevelScale
                filterType,
                CP_FIXUP_PULL_LINEAR, // FixupType
                1,                    // FixupWidth
                true,                 // bUseSolidAngle
                16,                   // GlossScale
                0,                    // GlossBias
                64);                  // SampleCountGGX

            AZStd::vector<float> output;
            for (int32 face = 0; face < 6; ++face)
            {
                for (int32 mip = 0; mip < mipCount; ++mip)
                {
                    const int32 size = faceSize >> mip;
                    const size_t offset = output.size();
                    output.resize(offset + size * size * 4);
                    processor.GetOutputFaceData(face, mip, CP_VAL_FLOAT32, 4, size * 4 * static_cast<int32>(sizeof(float)),
                        output.data() + offset, 1.0f, 1.0f);
                }
            }
            return output;
        }

        // FNV-1a over the bytes of the output: a known answer for the single-threaded output, recorded from the face-split
        // filter before rows were scheduled across threads, so that a scheduling defect common to every thread count is
        // caught too.
        AZ::u64 Digest(const AZStd::vector<float>& values)
        {
            AZ::u64 hash = 0xCBF29CE484222325ull;
            const unsigned char* bytes = reinterpret_cast<const unsigned char*>(values.data());
            for (size_t i = 0; i < values.size() * sizeof(float); ++i)
            {
                hash = (hash ^ bytes[i]) * 0x100000001B3ull;
            }
            return hash;
        }

        void ExpectThreadedEqualsSingleThreaded(int32 filterType, AZ::u64 expectedDigest)
        {
            constexpr int32 FaceSize = 32;
            constexpr int32 MipCount = 5;
            const AZStd::vector<float> single = FilterRandomCubemap(1, filterType, FaceSize, MipCount);
            ASSERT_EQ(single.size(), size_t(6 * 4 * (32 * 32 + 16 * 16 + 8 * 8 + 4 * 4 + 2 * 2)));
            bool anyNonZero = false;
            for (float value : single)
            {
                anyNonZero = anyNonZero || value != 0.0f;
            }
            EXPECT_TRUE(anyNonZero) << "the filter produced an empty cubemap; the comparison would prove nothing";
            EXPECT_EQ(Digest(single), expectedDigest) << "filter type " << filterType << ": digest 0x" << AZStd::string::format("%016llX", Digest(single)).c_str();
            // 7, 20 and 32 threads: more threads than faces; at the 2x2 mip (12 rows) more threads than rows
            for (int32 threads : { 2, 3, 6, 7, 20, 32 })
            {
                const AZStd::vector<float> threaded = FilterRandomCubemap(threads, filterType, FaceSize, MipCount);
                ASSERT_EQ(threaded.size(), single.size());
                // bit-for-bit: the same float operations in the same order for every texel
                EXPECT_EQ(memcmp(threaded.data(), single.data(), single.size() * sizeof(float)), 0)
                    << "filter type " << filterType << ", " << threads << " threads";
            }
        }
    }

    namespace
    {
        // A seeded random 256x128 RGBA32F latitude-longitude map (values 0 to 4, exact in float).
        ImageProcessingAtom::IImageObjectPtr RandomLatLongMap()
        {
            using namespace ImageProcessingAtom;
            IImageObjectPtr image(IImageObject::CreateImage(256, 128, 1, ePixelFormat_R32G32B32A32F));
            AZ::u8* pixels = nullptr;
            AZ::u32 pitch = 0;
            image->GetImagePointer(0, pixels, pitch);
            AZ::u64 state = 0x1A7105EEDull;
            for (AZ::u32 row = 0; row < 128; ++row)
            {
                float* values = reinterpret_cast<float*>(pixels + row * pitch);
                for (AZ::u32 i = 0; i < 256 * 4; ++i)
                {
                    AZ::u64 z = (state += 0x9E3779B97F4A7C15ull);
                    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
                    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
                    values[i] = static_cast<float>((z ^ (z >> 31)) % 4096) / 1024.0f;
                }
            }
            return image;
        }

        AZStd::vector<float> CubemapTexels(const ImageProcessingAtom::IImageObjectPtr& cubemap)
        {
            AZ::u8* pixels = nullptr;
            AZ::u32 pitch = 0;
            cubemap->GetImagePointer(0, pixels, pitch);
            const AZ::u32 width = cubemap->GetWidth(0);
            const AZ::u32 height = cubemap->GetHeight(0);
            AZStd::vector<float> texels(width * height * 4);
            for (AZ::u32 row = 0; row < height; ++row)
            {
                memcpy(texels.data() + row * width * 4, pixels + row * pitch, width * 4 * sizeof(float));
            }
            return texels;
        }
    }

    using CubeMapProcessorThreadsTest = LeakDetectionFixture;

    // The conversion creates the pixel format table on first use; it is destroyed after each case, as ImageProcessingTest does.
    class LatLongToCubemapTest : public LeakDetectionFixture
    {
    protected:
        void TearDown() override
        {
            ImageProcessingAtom::CPixelFormats::DestroyInstance();
            LeakDetectionFixture::TearDown();
        }
    };

    TEST_F(LatLongToCubemapTest, OutputMatchesTheKnownAnswerForAnyNumberOfThreads)
    {
        using ImageProcessingAtom::ConvertLatLongMapToCubemap;
        const ImageProcessingAtom::IImageObjectPtr latLongMap = RandomLatLongMap();

        // known answer recorded from the conversion before it ran on several threads
        const ImageProcessingAtom::IImageObjectPtr cubemap = ConvertLatLongMapToCubemap(latLongMap);
        ASSERT_NE(cubemap, nullptr);
        EXPECT_EQ(cubemap->GetWidth(0), 64u);
        EXPECT_EQ(cubemap->GetHeight(0), 64u * 6);
        const AZStd::vector<float> texels = CubemapTexels(cubemap);
        EXPECT_EQ(Digest(texels), 0x37F4D24F39B05D79ull) << "digest 0x" << AZStd::string::format("%016llX", Digest(texels)).c_str();

        // 0 is taken as 1 thread; 64 threads: more than the hardware has here
        for (AZ::u32 threads : { 0u, 1u, 2u, 3u, 7u, 20u, 64u })
        {
            const ImageProcessingAtom::IImageObjectPtr threaded = ConvertLatLongMapToCubemap(latLongMap, threads);
            ASSERT_NE(threaded, nullptr);
            const AZStd::vector<float> threadedTexels = CubemapTexels(threaded);
            ASSERT_EQ(threadedTexels.size(), texels.size());
            EXPECT_EQ(memcmp(threadedTexels.data(), texels.data(), texels.size() * sizeof(float)), 0) << threads << " threads";
        }
    }

    namespace
    {
        AZ::u64 NextRandom(AZ::u64& state)
        {
            AZ::u64 z = (state += 0x9E3779B97F4A7C15ull);
            z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
            z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
            return z ^ (z >> 31);
        }

        // Every byte of every mip of the image (rows only, without pitch padding).
        AZStd::vector<AZ::u8> ImageBytes(const ImageProcessingAtom::IImageObjectPtr& image)
        {
            const AZ::u32 pixelBytes =
                ImageProcessingAtom::CPixelFormats::GetInstance().GetPixelFormatInfo(image->GetPixelFormat())->bitsPerBlock / 8;
            AZStd::vector<AZ::u8> bytes;
            for (AZ::u32 mip = 0; mip < image->GetMipCount(); ++mip)
            {
                AZ::u8* pixels = nullptr;
                AZ::u32 pitch = 0;
                image->GetImagePointer(mip, pixels, pitch);
                const AZ::u32 rowBytes = image->GetWidth(mip) * pixelBytes;
                for (AZ::u32 row = 0; row < image->GetHeight(mip); ++row)
                {
                    bytes.insert(bytes.end(), pixels + row * pitch, pixels + row * pitch + rowBytes);
                }
            }
            return bytes;
        }

        AZ::u64 DigestBytes(const AZStd::vector<AZ::u8>& bytes)
        {
            AZ::u64 hash = 0xCBF29CE484222325ull;
            for (AZ::u8 byte : bytes)
            {
                hash = (hash ^ byte) * 0x100000001B3ull;
            }
            return hash;
        }

        // Fills every mip of an image with seeded random bytes; for float formats, random values 0 to 1.25 (exact in float).
        void FillRandom(const ImageProcessingAtom::IImageObjectPtr& image, AZ::u64 seed)
        {
            const bool isFloat = image->GetPixelFormat() == ImageProcessingAtom::ePixelFormat_R32G32B32A32F;
            for (AZ::u32 mip = 0; mip < image->GetMipCount(); ++mip)
            {
                AZ::u8* pixels = nullptr;
                AZ::u32 pitch = 0;
                image->GetImagePointer(mip, pixels, pitch);
                for (AZ::u32 row = 0; row < image->GetHeight(mip); ++row)
                {
                    if (isFloat)
                    {
                        float* values = reinterpret_cast<float*>(pixels + row * pitch);
                        for (AZ::u32 i = 0; i < image->GetWidth(mip) * 4; ++i)
                        {
                            values[i] = static_cast<float>(NextRandom(seed) % 5121) / 4096.0f;
                        }
                    }
                    else
                    {
                        for (AZ::u32 i = 0; i < pitch; ++i)
                        {
                            pixels[row * pitch + i] = static_cast<AZ::u8>(NextRandom(seed));
                        }
                    }
                }
            }
        }

        // A 512x256 RGBA16F image with random colors whose alpha is alphaOf(pixelIndex) (half-float bits).
        template<class AlphaOf>
        ImageProcessingAtom::IImageObjectPtr HalfImageWithAlpha(const AlphaOf& alphaOf)
        {
            using namespace ImageProcessingAtom;
            IImageObjectPtr image(IImageObject::CreateImage(512, 256, 1, ePixelFormat_R16G16B16A16F));
            AZ::u8* pixels = nullptr;
            AZ::u32 pitch = 0;
            image->GetImagePointer(0, pixels, pitch);
            AZ::u64 state = 0xA1FAull;
            for (AZ::u32 row = 0; row < 256; ++row)
            {
                AZ::u16* halves = reinterpret_cast<AZ::u16*>(pixels + row * pitch);
                for (AZ::u32 x = 0; x < 512; ++x)
                {
                    halves[x * 4 + 0] = static_cast<AZ::u16>(NextRandom(state) % 0x3C00);
                    halves[x * 4 + 1] = static_cast<AZ::u16>(NextRandom(state) % 0x3C00);
                    halves[x * 4 + 2] = static_cast<AZ::u16>(NextRandom(state) % 0x3C00);
                    halves[x * 4 + 3] = alphaOf(row * 512 + x);
                }
            }
            return image;
        }
    }

    // The pixel format table is created on first use; it is destroyed after each case, as ImageProcessingTest does.
    using PixelLoopsTest = LatLongToCubemapTest;

    TEST_F(CubeMapProcessorThreadsTest, ForEachChunkOnThreads_VisitsEveryIndexOnceInChunkSizedRanges)
    {
        for (AZ::u32 count : { 0u, 1u, 5u, 16u, 17u, 1000u, 40961u })
        {
            for (AZ::u32 chunkSize : { 1u, 3u, 16u, 4096u })
            {
                for (AZ::u32 threads : { 0u, 1u, 2u, 7u, 20u, 64u })
                {
                    AZStd::vector<AZStd::atomic<AZ::u32>> visits(count);
                    AZStd::atomic<AZ::u32> badRanges{ 0 };
                    ImageProcessingAtom::ForEachChunkOnThreads(count, chunkSize, threads, [&](AZ::u32 begin, AZ::u32 end)
                    {
                        // a range starts on a chunk boundary and is a whole chunk, or the rest of [0, count)
                        if (begin % chunkSize != 0 || end <= begin || end - begin != AZ::GetMin(chunkSize, count - begin))
                        {
                            ++badRanges;
                        }
                        for (AZ::u32 i = begin; i < end && i < count; ++i)
                        {
                            ++visits[i];
                        }
                    });
                    EXPECT_EQ(badRanges.load(), 0u) << count << " " << chunkSize << " " << threads;
                    AZ::u32 notOnce = 0;
                    for (const AZStd::atomic<AZ::u32>& visit : visits)
                    {
                        notOnce += visit.load() != 1 ? 1 : 0;
                    }
                    EXPECT_EQ(notOnce, 0u) << count << " " << chunkSize << " " << threads;
                }
            }
        }
    }

    TEST_F(PixelLoopsTest, GammaToLinear_MatchesTheKnownAnswer)
    {
        using namespace ImageProcessingAtom;
        // known answers recorded from the single-threaded conversion: float input with 3 mips, and 8-bit input
        IImageObjectPtr floatImage(IImageObject::CreateImage(256, 128, 3, ePixelFormat_R32G32B32A32F));
        FillRandom(floatImage, 0x6A33A1ull);
        ImageToProcess floatProcess(floatImage);
        ASSERT_TRUE(floatProcess.GammaToLinearRGBA32F(true));
        const AZ::u64 floatDigest = DigestBytes(ImageBytes(floatProcess.Get()));
        EXPECT_EQ(floatDigest, 0xAF38BAE40A315B02ull) << "float digest 0x" << AZStd::string::format("%016llX", floatDigest).c_str();

        IImageObjectPtr byteImage(IImageObject::CreateImage(256, 128, 1, ePixelFormat_R8G8B8A8));
        FillRandom(byteImage, 0x6A33A2ull);
        ImageToProcess byteProcess(byteImage);
        ASSERT_TRUE(byteProcess.GammaToLinearRGBA32F(true));
        const AZ::u64 byteDigest = DigestBytes(ImageBytes(byteProcess.Get()));
        EXPECT_EQ(byteDigest, 0x02399FF998D3A50Cull) << "byte digest 0x" << AZStd::string::format("%016llX", byteDigest).c_str();
    }

    TEST_F(PixelLoopsTest, AlphaContent_KnownAnswers)
    {
        using ImageProcessingAtom::EAlphaContent;
        constexpr AZ::u16 Zero = 0x0000, One = 0x3C00, Half = 0x3800;
        constexpr AZ::u32 PixelCount = 512 * 256;
        EXPECT_EQ(HalfImageWithAlpha([](AZ::u32) { return Zero; })->GetAlphaContent(), EAlphaContent::eAlphaContent_OnlyBlack);
        EXPECT_EQ(HalfImageWithAlpha([](AZ::u32) { return One; })->GetAlphaContent(), EAlphaContent::eAlphaContent_OnlyWhite);
        EXPECT_EQ(HalfImageWithAlpha([](AZ::u32 i) { return i % 7 == 3 ? Zero : One; })->GetAlphaContent(),
            EAlphaContent::eAlphaContent_OnlyBlackAndWhite);
        EXPECT_EQ(HalfImageWithAlpha([](AZ::u32 i) { return i == PixelCount - 1 ? Zero : One; })->GetAlphaContent(),
            EAlphaContent::eAlphaContent_OnlyBlackAndWhite);
        for (AZ::u32 grey : { 0u, PixelCount / 2 + 1, PixelCount - 1 })
        {
            EXPECT_EQ(HalfImageWithAlpha([grey](AZ::u32 i) { return i == grey ? Half : (i % 2 ? Zero : One); })->GetAlphaContent(),
                EAlphaContent::eAlphaContent_Greyscale) << "grey pixel " << grey;
        }
        EXPECT_EQ(HalfImageWithAlpha([](AZ::u32 i) { return i == PixelCount - 1 ? Half : One; })->GetAlphaContent(),
            EAlphaContent::eAlphaContent_Greyscale);
    }

    namespace
    {
        // Compresses seeded random 32x32 images with 2 mips (8-bit and float sources) to every BC format CTSquisher supports
        // and returns, for the given colour weights, one digest over all the outputs (a format without output adds a marker)
        // and each format's own digest for diagnosis.
        AZ::u64 SquishDigest(const AZ::Vector3& weights, bool floatSource, AZStd::string& perFormat)
        {
            using namespace ImageProcessingAtom;
            const EPixelFormat formats[] = { ePixelFormat_BC1, ePixelFormat_BC1a, ePixelFormat_BC3, ePixelFormat_BC3t, ePixelFormat_BC4,
                ePixelFormat_BC4s, ePixelFormat_BC5, ePixelFormat_BC5s, ePixelFormat_BC6UH, ePixelFormat_BC7, ePixelFormat_BC7t };
            CTSquisher squisher;
            ICompressor::CompressOption option;
            option.rgbWeight = weights;
            AZStd::vector<AZ::u8> all;
            const bool uniformWeights = weights.IsClose(AZ::Vector3(0.3333f, 0.3334f, 0.3333f), 0.0f);
            for (EPixelFormat format : formats)
            {
                // BC5 holds two channels of a normal map, which have no colour weights: with non-uniform weights squish
                // asserts on its range (squish-ccr alpha.cpp 'min5 >= min'; recorded in it. 661), so only uniform weights
                if (!uniformWeights && (format == ePixelFormat_BC5 || format == ePixelFormat_BC5s))
                {
                    continue;
                }

                // a fresh source each time (CompressImage clamps float sources in place), in the format the compressor asks for
                // (BC5 and BC6 need float sources)
                const EPixelFormat sourceFormat =
                    squisher.GetSuggestedUncompressedFormat(format, floatSource ? ePixelFormat_R32G32B32A32F : ePixelFormat_R8G8B8A8);
                IImageObjectPtr source(IImageObject::CreateImage(32, 32, 2, sourceFormat));
                FillRandom(source, 0x5C1DA7ull + static_cast<AZ::u64>(format));
                const IImageObjectPtr compressed = squisher.CompressImage(source, format, &option);
                if (!compressed)
                {
                    all.push_back(0xEE);
                    perFormat += AZStd::string::format(" %d:none", static_cast<int>(format));
                    continue;
                }
                AZStd::vector<AZ::u8> bytes;
                for (AZ::u32 mip = 0; mip < compressed->GetMipCount(); ++mip)
                {
                    AZ::u8* data = nullptr;
                    AZ::u32 pitch = 0;
                    compressed->GetImagePointer(mip, data, pitch);
                    bytes.insert(bytes.end(), data, data + compressed->GetMipBufSize(mip));
                }
                perFormat += AZStd::string::format(" %d:%016llX", static_cast<int>(format), DigestBytes(bytes));
                all.insert(all.end(), bytes.begin(), bytes.end());
            }
            return DigestBytes(all);
        }
    }

    TEST_F(PixelLoopsTest, SquishCompression_MatchesTheKnownAnswers)
    {
        // known answers recorded from the single-threaded block compression
        const AZ::Vector3 uniform(0.3333f, 0.3334f, 0.3333f);
        const AZ::Vector3 perceptual(0.2126f, 0.7152f, 0.0722f);
        struct Case { AZ::Vector3 weights; bool floatSource; AZ::u64 expected; const char* name; };
        const Case cases[] = {
            { uniform, false, 0x2A59198740E1542Full, "8-bit, uniform" },
            { perceptual, false, 0x490A5B88AB2FAC30ull, "8-bit, perceptual" },
            { uniform, true, 0x88DF24EA16CE3472ull, "float, uniform" },
            { perceptual, true, 0xC7E9996C98E01A4Dull, "float, perceptual" },
        };
        for (const Case& c : cases)
        {
            AZStd::string perFormat;
            const AZ::u64 digest = SquishDigest(c.weights, c.floatSource, perFormat);
            EXPECT_EQ(digest, c.expected) << c.name << ": digest 0x" << AZStd::string::format("%016llX", digest).c_str() << " formats" << perFormat.c_str();
        }
    }

    // PixelLoopsTest: creating the images creates the pixel format table, which the fixture destroys after the case
    TEST_F(PixelLoopsTest, SquishBlockRows_ThreadedOutputIsBitIdenticalToOneChunk)
    {
        using namespace ImageProcessingAtom;
        // 64x48: 16 blocks per row, 12 block rows; one row per chunk on several threads against all rows in one chunk
        constexpr unsigned int Width = 64, Height = 48;
        struct Output
        {
            AZStd::vector<AZ::u8> bytes;
        };
        auto compress = [&](const void* pixels, unsigned int pitch, CryTextureSquisher::EBufferType type, CryTextureSquisher::ECodingPreset preset,
                            bool perceptual, unsigned int threads, unsigned int blocksPerChunk)
        {
            Output output;
            output.bytes.assign((Width / 4) * (Height / 4) * 16, 0xCD);
            CryTextureSquisher::CompressorParameters parameters;
            parameters.srcType = type;
            parameters.srcBuffer = pixels;
            parameters.width = Width;
            parameters.height = Height;
            parameters.pitch = pitch;
            parameters.preset = preset;
            parameters.quality = CryTextureSquisher::eQualityProfile_Medium;
            parameters.perceptual = perceptual;
            parameters.weights[0] = perceptual ? 0.2126f : 0.3333f;
            parameters.weights[1] = perceptual ? 0.7152f : 0.3334f;
            parameters.weights[2] = perceptual ? 0.0722f : 0.3333f;
            parameters.weights[3] = 1.0f;
            parameters.userPtr = &output;
            parameters.userInt = 0;
            parameters.userOutputFunction = [](const CryTextureSquisher::CompressorParameters& p, const void* data, unsigned int size, unsigned int oy, unsigned int ox)
            {
                Output* out = static_cast<Output*>(p.userPtr);
                memcpy(out->bytes.data() + size * ((p.width / 4) * oy + ox), data, size);
            };
            parameters.threadCount = threads;
            parameters.blocksPerChunk = blocksPerChunk;
            CryTextureSquisher::Compress(parameters);
            return output.bytes;
        };

        IImageObjectPtr bytes(IImageObject::CreateImage(Width, Height, 1, ePixelFormat_R8G8B8A8));
        FillRandom(bytes, 0xB10C5ull);
        IImageObjectPtr floats(IImageObject::CreateImage(Width, Height, 1, ePixelFormat_R32G32B32A32F));
        FillRandom(floats, 0xB10C6ull);
        struct Case { IImageObjectPtr image; CryTextureSquisher::EBufferType type; CryTextureSquisher::ECodingPreset preset; bool perceptual; };
        const Case cases[] = {
            { bytes, CryTextureSquisher::eBufferType_uint8, CryTextureSquisher::eCompressorPreset_BC1U, false },
            { bytes, CryTextureSquisher::eBufferType_uint8, CryTextureSquisher::eCompressorPreset_BC1U, true },
            { bytes, CryTextureSquisher::eBufferType_uint8, CryTextureSquisher::eCompressorPreset_BC3U, true },
            { bytes, CryTextureSquisher::eBufferType_uint8, CryTextureSquisher::eCompressorPreset_BC4U, false },
            { bytes, CryTextureSquisher::eBufferType_uint8, CryTextureSquisher::eCompressorPreset_BC7U, false },
            { floats, CryTextureSquisher::eBufferType_ufloat, CryTextureSquisher::eCompressorPreset_BC6UH, false },
        };
        for (const Case& c : cases)
        {
            AZ::u8* pixels = nullptr;
            AZ::u32 pitch = 0;
            c.image->GetImagePointer(0, pixels, pitch);
            const AZStd::vector<AZ::u8> oneChunk = compress(pixels, pitch, c.type, c.preset, c.perceptual, 1, 1u << 30);
            bool written = false;
            for (AZ::u8 byte : oneChunk)
            {
                written = written || byte != 0xCD;
            }
            EXPECT_TRUE(written) << "preset " << c.preset << ": nothing was written; the comparison would prove nothing";
            for (unsigned int threads : { 1u, 2u, 7u, 20u })
            {
                const AZStd::vector<AZ::u8> rows = compress(pixels, pitch, c.type, c.preset, c.perceptual, threads, 1);
                EXPECT_EQ(rows, oneChunk) << "preset " << c.preset << (c.perceptual ? " perceptual, " : " uniform, ") << threads << " threads";
            }
        }
    }

    TEST_F(PixelLoopsTest, SquishCompression_RefusesASourceItCannotEncode)
    {
        using namespace ImageProcessingAtom;
        // squish-ccr has no BC6 encoder for 8-bit data: CompressImage must refuse such a source (nullptr, which ConvertFormat
        // reports as an error) instead of calling an encoder that was never set
        CTSquisher squisher;
        IImageObjectPtr bytes(IImageObject::CreateImage(32, 32, 1, ePixelFormat_R8G8B8A8));
        FillRandom(bytes, 0xBC6ull);
        EXPECT_EQ(squisher.CompressImage(bytes, ePixelFormat_BC6UH, nullptr), nullptr);

        // the sources it can encode still compress: 8-bit to BC5 (squish has that encoder) and float to BC6
        EXPECT_NE(squisher.CompressImage(bytes, ePixelFormat_BC5, nullptr), nullptr);
        IImageObjectPtr floats(IImageObject::CreateImage(32, 32, 1, ePixelFormat_R32G32B32A32F));
        FillRandom(floats, 0xBC6Full);
        EXPECT_NE(squisher.CompressImage(floats, ePixelFormat_BC6UH, nullptr), nullptr);
    }

    // ASTCCompressor runs its worker threads as jobs: a job manager and global job context as ImageProcessingTest sets them up
    class AstcTest : public PixelLoopsTest
    {
    protected:
        void SetUp() override
        {
            PixelLoopsTest::SetUp();
            AZ::JobManagerDesc jobManagerDesc;
            const uint32_t workerCount = jobManagerDesc.GetWorkerThreadCount(AZStd::thread::hardware_concurrency());
            for (uint32_t i = 0; i < workerCount; ++i)
            {
                jobManagerDesc.m_workerThreads.push_back(AZ::JobManagerThreadDesc());
            }
            m_jobManager = AZStd::make_unique<AZ::JobManager>(jobManagerDesc);
            m_jobContext = AZStd::make_unique<AZ::JobContext>(*m_jobManager);
            AZ::JobContext::SetGlobalContext(m_jobContext.get());
        }

        void TearDown() override
        {
            AZ::JobContext::SetGlobalContext(nullptr);
            m_jobContext.reset();
            m_jobManager.reset();
            PixelLoopsTest::TearDown();
        }

        AZStd::unique_ptr<AZ::JobManager> m_jobManager;
        AZStd::unique_ptr<AZ::JobContext> m_jobContext;
    };

    TEST_F(AstcTest, RoundTrip_MatchesTheKnownAnswers)
    {
        using namespace ImageProcessingAtom;
        // known answers recorded from single-threaded decompression: seeded random sources with 2 mips are compressed (fast
        // quality) and decompressed; one digest over the compressed bytes and the decompressed pixels of every case
        auto mipBytes = [](const IImageObjectPtr& image)
        {
            AZStd::vector<AZ::u8> bytes;
            for (AZ::u32 mip = 0; mip < image->GetMipCount(); ++mip)
            {
                AZ::u8* data = nullptr;
                AZ::u32 pitch = 0;
                image->GetImagePointer(mip, data, pitch);
                bytes.insert(bytes.end(), data, data + image->GetMipBufSize(mip));
            }
            return bytes;
        };
        struct Case { EPixelFormat source; AZ::u32 size; EPixelFormat astc; bool hdr; EPixelFormat decoded; AZ::u64 expected; const char* name; };
        const Case cases[] = {
            { ePixelFormat_R8G8B8A8, 128, ePixelFormat_ASTC_4x4, false, ePixelFormat_R8G8B8A8, 0xEC097D2BADF14CBDull, "RGBA8 128 4x4 -> RGBA8" },
            { ePixelFormat_R8G8B8A8, 128, ePixelFormat_ASTC_8x8, false, ePixelFormat_R32G32B32A32F, 0x703ADF38EC70BEBCull, "RGBA8 128 8x8 -> RGBA32F" },
            { ePixelFormat_R32G32B32A32F, 96, ePixelFormat_ASTC_6x6, true, ePixelFormat_R32G32B32A32F, 0xEB9196B7FC5F3810ull, "RGBA32F HDR 96 6x6 -> RGBA32F" },
        };
        ASTCCompressor astc;
        ICompressor::CompressOption option;
        option.compressQuality = ICompressor::eQuality_Fast;
        for (const Case& c : cases)
        {
            IImageObjectPtr source(IImageObject::CreateImage(c.size, c.size, 2, c.source));
            FillRandom(source, 0xA57Cull + c.size);
            if (c.hdr)
            {
                source->AddImageFlags(EIF_HDR);
            }
            const IImageObjectPtr compressed = astc.CompressImage(source, c.astc, &option);
            ASSERT_NE(compressed, nullptr) << c.name;
            const IImageObjectPtr decoded = astc.DecompressImage(compressed, c.decoded);
            ASSERT_NE(decoded, nullptr) << c.name;
            AZStd::vector<AZ::u8> all = mipBytes(compressed);
            const AZStd::vector<AZ::u8> pixels = ImageBytes(decoded);
            all.insert(all.end(), pixels.begin(), pixels.end());
            const AZ::u64 digest = DigestBytes(all);
            EXPECT_EQ(digest, c.expected) << c.name << ": digest 0x" << AZStd::string::format("%016llX", digest).c_str()
                << " (decoded alone 0x" << AZStd::string::format("%016llX", DigestBytes(pixels)).c_str() << ")";
        }
    }

    TEST_F(CubeMapProcessorThreadsTest, CosineFilter_ThreadedOutputIsBitIdenticalToSingleThreaded)
    {
        ExpectThreadedEqualsSingleThreaded(CP_FILTER_TYPE_COSINE, 0xD3B96400381C4F9Eull);
    }

    TEST_F(CubeMapProcessorThreadsTest, CosinePowerFilter_ThreadedOutputIsBitIdenticalToSingleThreaded)
    {
        ExpectThreadedEqualsSingleThreaded(CP_FILTER_TYPE_COSINE_POWER, 0x4AA0BC9598A3C0B2ull);
    }

    TEST_F(CubeMapProcessorThreadsTest, GgxFilter_ThreadedOutputIsBitIdenticalToSingleThreaded)
    {
        ExpectThreadedEqualsSingleThreaded(CP_FILTER_TYPE_GGX, 0x95BB7D38E84387BDull);
    }
} // namespace UnitTest
