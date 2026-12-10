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
} // namespace UnitTest
