/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/UnitTest/TestTypes.h>
#include <AzCore/std/containers/vector.h>

#include <CCubeMapProcessor.h>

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

        void ExpectThreadedEqualsSingleThreaded(int32 filterType)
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
            for (int32 threads : { 2, 3, 6 })
            {
                const AZStd::vector<float> threaded = FilterRandomCubemap(threads, filterType, FaceSize, MipCount);
                ASSERT_EQ(threaded.size(), single.size());
                // bit-for-bit: the same float operations in the same order for every texel
                EXPECT_EQ(memcmp(threaded.data(), single.data(), single.size() * sizeof(float)), 0)
                    << "filter type " << filterType << ", " << threads << " threads";
            }
        }
    }

    using CubeMapProcessorThreadsTest = LeakDetectionFixture;

    TEST_F(CubeMapProcessorThreadsTest, CosineFilter_ThreadedOutputIsBitIdenticalToSingleThreaded)
    {
        ExpectThreadedEqualsSingleThreaded(CP_FILTER_TYPE_COSINE);
    }

    TEST_F(CubeMapProcessorThreadsTest, CosinePowerFilter_ThreadedOutputIsBitIdenticalToSingleThreaded)
    {
        ExpectThreadedEqualsSingleThreaded(CP_FILTER_TYPE_COSINE_POWER);
    }

    TEST_F(CubeMapProcessorThreadsTest, GgxFilter_ThreadedOutputIsBitIdenticalToSingleThreaded)
    {
        ExpectThreadedEqualsSingleThreaded(CP_FILTER_TYPE_GGX);
    }
} // namespace UnitTest
