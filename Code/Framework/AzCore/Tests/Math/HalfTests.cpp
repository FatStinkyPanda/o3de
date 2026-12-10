/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/Math/Half.h>
#include <AzCore/std/bit.h>
#include <AzCore/UnitTest/TestTypes.h>

namespace UnitTest
{
    namespace
    {
        bool IsNaNHalf(AZ::u16 h)
        {
            return (h & 0x7C00u) == 0x7C00u && (h & 0x03FFu) != 0;
        }

        float FloatFromBits(AZ::u32 bits)
        {
            return AZStd::bit_cast<float>(bits);
        }

        AZ::u32 BitsFromFloat(float value)
        {
            return AZStd::bit_cast<AZ::u32>(value);
        }
    } // namespace

    // Known answers from the IEEE 754 binary16 format.
    static_assert(AZ::FloatToHalfBits(0.0f) == 0x0000);
    static_assert(AZ::FloatToHalfBits(-0.0f) == 0x8000);
    static_assert(AZ::FloatToHalfBits(1.0f) == 0x3C00);
    static_assert(AZ::FloatToHalfBits(-2.0f) == 0xC000);
    static_assert(AZ::FloatToHalfBits(65504.0f) == 0x7BFF);
    static_assert(AZ::HalfBitsToFloat(0x7BFF) == 65504.0f);
    static_assert(AZ::HalfBitsToFloat(0x0001) == 5.9604644775390625e-8f); // 2^-24, the smallest subnormal
    static_assert(AZ::HalfBitsToFloat(0x0400) == 6.103515625e-5f);        // 2^-14, the smallest normal

    TEST(MATH_Half, FloatToHalf_KnownAnswers)
    {
        EXPECT_EQ(0x7BFF, AZ::FloatToHalfBits(65519.99609375f));               // just below the midpoint to infinity
        EXPECT_EQ(0x7C00, AZ::FloatToHalfBits(65520.0f));                      // the midpoint rounds to infinity
        EXPECT_EQ(0x7C00, AZ::FloatToHalfBits(65536.0f));                      // beyond the half range up to twice it:
        EXPECT_EQ(0x7C00, AZ::FloatToHalfBits(100000.0f));                     // infinity (an overflow threshold set at twice
        EXPECT_EQ(0x7C00, AZ::FloatToHalfBits(131008.0f));                     // the range turns these into NaN patterns)
        EXPECT_EQ(0x7C00, AZ::FloatToHalfBits(1.0e10f));
        EXPECT_EQ(0xFC00, AZ::FloatToHalfBits(-1.0e10f));
        EXPECT_EQ(0x7C00, AZ::FloatToHalfBits(AZStd::numeric_limits<float>::infinity()));
        EXPECT_EQ(0xFC00, AZ::FloatToHalfBits(-AZStd::numeric_limits<float>::infinity()));
        EXPECT_TRUE(IsNaNHalf(AZ::FloatToHalfBits(AZStd::numeric_limits<float>::quiet_NaN())));
        EXPECT_EQ(0x0000, AZ::FloatToHalfBits(FloatFromBits(0x33000000u)));   // 2^-25: tie between 0 and 2^-24, to even 0
        EXPECT_EQ(0x0001, AZ::FloatToHalfBits(FloatFromBits(0x33000001u)));   // just above 2^-25
        EXPECT_EQ(0x0002, AZ::FloatToHalfBits(FloatFromBits(0x33C00000u)));   // 1.5 * 2^-24: tie, to even 2 * 2^-24
        EXPECT_EQ(0x0000, AZ::FloatToHalfBits(1.0e-30f));                     // far below half precision
        EXPECT_EQ(0x8000, AZ::FloatToHalfBits(-1.0e-30f));
        EXPECT_EQ(0x03FF, AZ::FloatToHalfBits(AZ::HalfBitsToFloat(0x03FF)));   // the largest subnormal
    }

    TEST(MATH_Half, HalfToFloat_InfinityAndNaN)
    {
        EXPECT_EQ(0x7F800000u, BitsFromFloat(AZ::HalfBitsToFloat(0x7C00)));
        EXPECT_EQ(0xFF800000u, BitsFromFloat(AZ::HalfBitsToFloat(0xFC00)));
        const AZ::u32 nan = BitsFromFloat(AZ::HalfBitsToFloat(0x7C01));     // a signalling NaN half becomes a quiet NaN
        EXPECT_EQ(0x7F800000u, nan & 0x7F800000u);
        EXPECT_NE(0u, nan & 0x00400000u);
    }

    // Every half: converting to float is exact, and converting back gives the same half (NaNs stay NaN).
    TEST(MATH_Half, EveryHalf_RoundTripsThroughFloat)
    {
        AZ::u32 wrong = 0;
        for (AZ::u32 h = 0; h <= 0xFFFFu; ++h)
        {
            const AZ::u16 half = static_cast<AZ::u16>(h);
            const AZ::u16 back = AZ::FloatToHalfBits(AZ::HalfBitsToFloat(half));
            if (IsNaNHalf(half) ? !IsNaNHalf(back) : back != half)
            {
                ++wrong;
            }
        }
        EXPECT_EQ(0u, wrong);
    }

    // Every rounding boundary: between two adjacent finite halves of the same sign, the exact midpoint (a float, since
    // halves have 11 significant bits) rounds to the one with an even last bit, and the floats just below and just
    // above the midpoint round to the nearer half. Covers every normal and subnormal step and the step to infinity.
    TEST(MATH_Half, EveryRoundingBoundary_RoundsToNearestEven)
    {
        AZ::u32 wrong = 0;
        for (AZ::u32 sign = 0; sign <= 0x8000u; sign += 0x8000u)
        {
            for (AZ::u32 h = 0; h < 0x7C00u; ++h)
            {
                const AZ::u16 lower = static_cast<AZ::u16>(sign | h);
                const AZ::u16 upper = static_cast<AZ::u16>(sign | (h + 1)); // 0x7BFF + 1 = infinity
                const float a = AZ::HalfBitsToFloat(lower);
                const float b = (h + 1 == 0x7C00u) ? (sign ? -65536.0f : 65536.0f) : AZ::HalfBitsToFloat(upper);
                const float midpoint = a + (b - a) * 0.5f; // exact: the halves differ in their last bits only
                const AZ::u32 midBits = BitsFromFloat(midpoint);
                const AZ::u16 even = (h & 1u) ? upper : lower;
                if (AZ::FloatToHalfBits(midpoint) != even)
                {
                    ++wrong;
                }
                if (AZ::FloatToHalfBits(FloatFromBits(midBits - 1)) != lower)
                {
                    ++wrong; // just below the midpoint (towards a): rounds to the lower half
                }
                if (AZ::FloatToHalfBits(FloatFromBits(midBits + 1)) != upper)
                {
                    ++wrong; // just above the midpoint (towards b): rounds to the upper half
                }
            }
        }
        EXPECT_EQ(0u, wrong);
    }
} // namespace UnitTest
