/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzCore/base.h>
#include <AzCore/std/bit.h>

namespace AZ
{
    //! Conversions between float and IEEE 754 binary16 ("half") bit patterns.
    //! Exact for every input: float to half rounds to the nearest half, ties to even; values beyond the half range
    //! become infinity, infinities stay infinities, NaNs stay (quiet) NaNs with their sign, and values below half
    //! precision become correctly rounded subnormals or zero. Half to float is exact (every half is a float).
    //! Integer operations only, so every platform and compiler gives the same bits.
    constexpr u16 FloatToHalfBits(float value)
    {
        const u32 bits = AZStd::bit_cast<u32>(value);
        const u32 sign = (bits >> 16) & 0x8000u;
        const u32 magnitude = bits & 0x7FFFFFFFu;

        if (magnitude >= 0x7F800000u)
        {
            // infinity stays infinity; NaN stays a quiet NaN keeping the top payload bits
            return static_cast<u16>(sign | (magnitude > 0x7F800000u ? (0x7E00u | ((magnitude >> 13) & 0x03FFu)) : 0x7C00u));
        }
        if (magnitude >= 0x477FF000u)
        {
            // 65520 and above round to infinity (65504 is the largest half; 65520 is the midpoint to the next step)
            return static_cast<u16>(sign | 0x7C00u);
        }
        if (magnitude >= 0x38800000u)
        {
            // normal half: rebias the exponent (127 -> 15) and round the 23-bit mantissa to 10 bits, ties to even
            const u32 rebiased = magnitude - 0x38000000u;
            const u32 roundBit = (rebiased >> 13) & 1u;
            return static_cast<u16>(sign | ((rebiased + 0x0FFFu + roundBit) >> 13));
        }
        if (magnitude < 0x33000000u)
        {
            // below half of the smallest subnormal (2^-25): rounds to zero (2^-25 itself is a tie and rounds to even 0)
            return static_cast<u16>(sign);
        }
        // subnormal half: value = mantissa * 2^(exponent - 150); the result counts units of 2^-24
        const u32 exponent = magnitude >> 23;               // 102 .. 112 here
        const u32 mantissa = (magnitude & 0x007FFFFFu) | 0x00800000u;
        const u32 shift = 126u - exponent;                  // 14 .. 24, so the shift is always defined
        const u32 halfUnits = mantissa >> shift;
        const u32 remainder = mantissa & ((1u << shift) - 1u);
        const u32 halfway = 1u << (shift - 1u);
        const u32 roundUp = (remainder > halfway || (remainder == halfway && (halfUnits & 1u))) ? 1u : 0u;
        return static_cast<u16>(sign | (halfUnits + roundUp));
    }

    constexpr float HalfBitsToFloat(u16 half)
    {
        const u32 sign = static_cast<u32>(half & 0x8000u) << 16;
        const u32 exponent = (half >> 10) & 0x1Fu;
        u32 mantissa = half & 0x03FFu;
        if (exponent == 0x1Fu)
        {
            // infinity, or NaN: payload kept and quieted, as IEEE 754 conversions do (a signalling NaN becomes quiet)
            return AZStd::bit_cast<float>(sign | 0x7F800000u | (mantissa != 0 ? (0x00400000u | (mantissa << 13)) : 0u));
        }
        if (exponent != 0)
        {
            return AZStd::bit_cast<float>(sign | ((exponent + 112u) << 23) | (mantissa << 13));
        }
        if (mantissa == 0)
        {
            return AZStd::bit_cast<float>(sign);
        }
        // subnormal half: normalize into a float
        u32 floatExponent = 113u;
        while ((mantissa & 0x0400u) == 0)
        {
            mantissa <<= 1;
            --floatExponent;
        }
        return AZStd::bit_cast<float>(sign | (floatExponent << 23) | ((mantissa & 0x03FFu) << 13));
    }

    //! A half stored as its 16 bits, for pixel and vertex data: exactly one u16, so arrays of Half can be read from and
    //! written to buffers of 16-bit floats in place.
    struct Half
    {
        Half() = default;
        constexpr explicit Half(float value)
            : h(FloatToHalfBits(value))
        {
        }
        constexpr operator float() const
        {
            return HalfBitsToFloat(h);
        }

        u16 h;
    };
    static_assert(sizeof(Half) == 2 && alignof(Half) == alignof(u16), "Half must have the layout of a 16-bit float");
} // namespace AZ
