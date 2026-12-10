/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzTest/AzTest.h>
#include <AzCore/std/containers/array.h>

#include <squish-ccr/squish.h>

namespace UnitTest
{
    // squish-ccr derives the 8-bit block endpoints of 16-bit input by shifting it right by 8 bits. Values at the ends of
    // the 16-bit range must give the same block as the matching 8-bit input, which takes no shift: full-range 16-bit
    // input (65535) is the same value as 8-bit 255, and 0 is 0. An endpoint outside the 8-bit range would be stored
    // as its low byte, turning alpha 1.0 into 0.0.
    class SquishCcrRangeTest : public ::testing::TestWithParam<int>
    {
    };

    TEST_P(SquishCcrRangeTest, Compress_RangeEnds16Bit_DecodeLike8Bit)
    {
        const int flags = GetParam();
        const AZStd::array<AZStd::pair<squish::u16, squish::u8>, 2> values = { { { 65535, 255 }, { 0, 0 } } };
        for (const auto& [value16, value8] : values)
        {
            AZStd::array<squish::u16, 64> rgba16;
            rgba16.fill(value16);
            AZStd::array<squish::u8, 64> rgba8;
            rgba8.fill(value8);

            AZStd::array<squish::u8, 16> block16 = {};
            AZStd::array<squish::u8, 16> block8 = {};
            squish::Compress(rgba16.data(), block16.data(), flags);
            squish::Compress(rgba8.data(), block8.data(), flags);

            AZStd::array<squish::u8, 64> decoded16 = {};
            AZStd::array<squish::u8, 64> decoded8 = {};
            squish::Decompress(decoded16.data(), block16.data(), flags);
            squish::Decompress(decoded8.data(), block8.data(), flags);

            for (size_t i = 0; i < decoded8.size(); ++i)
            {
                EXPECT_EQ(decoded16[i], decoded8[i]) << "flags " << flags << ", 16-bit value " << value16 << ", byte " << i;
            }
        }
    }

    // The test parameter type is int: squish's flag enumerators are passed as int, the type squish's API takes.
    INSTANTIATE_TEST_SUITE_P(
        SquishCcr,
        SquishCcrRangeTest,
        ::testing::Values(static_cast<int>(squish::kBtc3), static_cast<int>(squish::kBtc4), static_cast<int>(squish::kBtc5)));

    // BC3 alpha, BC4 and BC5 have a 6-interpolant mode whose palette holds the two end points, four values between
    // them, and the fixed values 0 and 255. A block of values in a narrow range plus an exact 0 and an exact 255 is
    // encoded best in that mode, with 0 and 255 exact. The encoder must find it: the decoded 0 and 255 are exact, and
    // the squared error is no worse than the best 8-interpolant encoding (found here by trying every end-point pair).
    struct SquishCcrSixInterpolantCase
    {
        int m_flags;
        AZStd::array<int, 2> m_channels; // decoded channels that carry the encoded value; -1 = unused
    };

    class SquishCcrSixInterpolantTest : public ::testing::TestWithParam<SquishCcrSixInterpolantCase>
    {
    };

    TEST_P(SquishCcrSixInterpolantTest, Compress_ExactEndsBesideNarrowRange_EncodesThemExactly)
    {
        const SquishCcrSixInterpolantCase& testCase = GetParam();
        const AZStd::array<int, 16> values = { 0, 255, 100, 104, 108, 112, 116, 120, 124, 128, 132, 136, 140, 110, 130, 120 };

        // the best squared error any 8-interpolant encoding (end point 0 > end point 1) can reach for these values
        long long best8 = -1;
        for (int e0 = 1; e0 < 256; ++e0)
        {
            for (int e1 = 0; e1 < e0; ++e1)
            {
                AZStd::array<int, 8> palette = { e0, e1 };
                for (int k = 1; k < 7; ++k)
                {
                    palette[k + 1] = ((7 - k) * e0 + k * e1) / 7;
                }
                long long error = 0;
                for (const int value : values)
                {
                    int nearest = 1 << 30;
                    for (const int entry : palette)
                    {
                        nearest = AZStd::min(nearest, (value - entry) * (value - entry));
                    }
                    error += nearest;
                }
                if (best8 < 0 || error < best8)
                {
                    best8 = error;
                }
            }
        }

        AZStd::array<squish::u8, 64> rgba;
        for (size_t i = 0; i < values.size(); ++i)
        {
            for (size_t c = 0; c < 4; ++c)
            {
                rgba[4 * i + c] = static_cast<squish::u8>(values[i]);
            }
        }
        AZStd::array<squish::u8, 16> block = {};
        AZStd::array<squish::u8, 64> decoded = {};
        squish::Compress(rgba.data(), block.data(), testCase.m_flags);
        squish::Decompress(decoded.data(), block.data(), testCase.m_flags);

        for (const int channel : testCase.m_channels)
        {
            if (channel < 0)
            {
                continue;
            }
            EXPECT_EQ(decoded[0 * 4 + channel], 0) << "flags " << testCase.m_flags << ", channel " << channel;
            EXPECT_EQ(decoded[1 * 4 + channel], 255) << "flags " << testCase.m_flags << ", channel " << channel;
            long long error = 0;
            for (size_t i = 0; i < values.size(); ++i)
            {
                const int difference = values[i] - decoded[4 * i + channel];
                error += difference * difference;
            }
            EXPECT_LE(error, best8) << "flags " << testCase.m_flags << ", channel " << channel;
        }
    }

    INSTANTIATE_TEST_SUITE_P(
        SquishCcr,
        SquishCcrSixInterpolantTest,
        ::testing::Values(
            SquishCcrSixInterpolantCase{ static_cast<int>(squish::kBtc3), { 3, -1 } },
            SquishCcrSixInterpolantCase{ static_cast<int>(squish::kBtc3 | squish::kAlphaIterativeFit), { 3, -1 } },
            SquishCcrSixInterpolantCase{ static_cast<int>(squish::kBtc4), { 0, -1 } },
            SquishCcrSixInterpolantCase{ static_cast<int>(squish::kBtc4 | squish::kAlphaIterativeFit), { 0, -1 } },
            SquishCcrSixInterpolantCase{ static_cast<int>(squish::kBtc5), { 0, 1 } },
            SquishCcrSixInterpolantCase{ static_cast<int>(squish::kBtc5 | squish::kAlphaIterativeFit), { 0, 1 } }));

    // The range and cluster colour fits start from the block's principal axis, found by power iteration. A block whose
    // colours lie on a line where red falls as green rises has an axis with a negative red component; the encoder must
    // use it. Reference: the encoding whose end points are the block's own end colours, each pixel taking its nearest
    // palette entry (the palette read back through squish's decoder). The encoder must be no worse than that.
    class SquishCcrPrincipalAxisTest : public ::testing::TestWithParam<int>
    {
    };

    TEST_P(SquishCcrPrincipalAxisTest, Compress_AxisWithNegativeRed_NoWorseThanEndColours)
    {
        const int flags = squish::kBtc1 | GetParam() | squish::kColourMetricUniform;
        AZStd::array<squish::u8, 64> rgba;
        for (int i = 0; i < 16; ++i)
        {
            rgba[4 * i + 0] = static_cast<squish::u8>(200 - 10 * i);
            rgba[4 * i + 1] = static_cast<squish::u8>(50 + 10 * i);
            rgba[4 * i + 2] = 100;
            rgba[4 * i + 3] = 255;
        }

        const auto to565 = [](int r, int g, int b)
        {
            return ((r * 31 + 127) / 255) << 11 | ((g * 63 + 127) / 255) << 5 | ((b * 31 + 127) / 255);
        };
        int color0 = to565(200, 50, 100);
        int color1 = to565(50, 200, 100);
        if (color0 < color1)
        {
            AZStd::swap(color0, color1); // color0 > color1 selects BC1's four-colour mode
        }
        AZStd::array<AZStd::array<int, 3>, 4> palette;
        for (int k = 0; k < 4; ++k)
        {
            const auto indices = static_cast<squish::u8>(k | k << 2 | k << 4 | k << 6);
            const AZStd::array<squish::u8, 8> block = { static_cast<squish::u8>(color0 & 255), static_cast<squish::u8>(color0 >> 8),
                                                        static_cast<squish::u8>(color1 & 255), static_cast<squish::u8>(color1 >> 8),
                                                        indices, indices, indices, indices };
            AZStd::array<squish::u8, 64> decoded = {};
            squish::Decompress(decoded.data(), block.data(), squish::kBtc1);
            palette[k] = { decoded[0], decoded[1], decoded[2] };
        }
        long long bound = 0;
        for (int i = 0; i < 16; ++i)
        {
            long long nearest = -1;
            for (const auto& entry : palette)
            {
                long long error = 0;
                for (int c = 0; c < 3; ++c)
                {
                    const int difference = rgba[4 * i + c] - entry[c];
                    error += difference * difference;
                }
                if (nearest < 0 || error < nearest)
                {
                    nearest = error;
                }
            }
            bound += nearest;
        }

        AZStd::array<squish::u8, 8> block = {};
        AZStd::array<squish::u8, 64> decoded = {};
        squish::Compress(rgba.data(), block.data(), flags);
        squish::Decompress(decoded.data(), block.data(), flags);
        long long error = 0;
        for (int i = 0; i < 16; ++i)
        {
            for (int c = 0; c < 3; ++c)
            {
                const int difference = rgba[4 * i + c] - decoded[4 * i + c];
                error += difference * difference;
            }
        }
        EXPECT_LE(error, bound) << "flags " << flags;
    }

    INSTANTIATE_TEST_SUITE_P(
        SquishCcr,
        SquishCcrPrincipalAxisTest,
        ::testing::Values(static_cast<int>(squish::kColourRangeFit), static_cast<int>(squish::kColourClusterFit)));
} // namespace UnitTest
