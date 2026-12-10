/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzCore/Math/Half.h>

typedef uint16 CryHalf;

typedef union floatint_union
{
    float f;
    uint32 i;
} floatint_union;

AZ_FORCE_INLINE CryHalf CryConvertFloatToHalf(const float Value)
{
    return AZ::FloatToHalfBits(Value);
}

AZ_FORCE_INLINE float CryConvertHalfToFloat(const CryHalf Value)
{
    return AZ::HalfBitsToFloat(Value);
}

struct CryHalf2
{
    CryHalf x;
    CryHalf y;

    CryHalf2()
    {
    }
    CryHalf2(CryHalf _x, CryHalf _y)
        : x(_x)
        , y(_y)
    {
    }
    CryHalf2(const CryHalf* const __restrict pArray)
    {
        x = pArray[0];
        y = pArray[1];
    }
    CryHalf2(float _x, float _y)
    {
        x = CryConvertFloatToHalf(_x);
        y = CryConvertFloatToHalf(_y);
    }
    CryHalf2(const float* const __restrict pArray)
    {
        x = CryConvertFloatToHalf(pArray[0]);
        y = CryConvertFloatToHalf(pArray[1]);
    }
    CryHalf2& operator= (const CryHalf2& Half2)
    {
        x = Half2.x;
        y = Half2.y;
        return *this;
    }

    bool operator !=(const CryHalf2& rhs) const
    {
        return x != rhs.x || y != rhs.y;
    }
};

struct CryHalf4
{
    CryHalf x;
    CryHalf y;
    CryHalf z;
    CryHalf w;

    CryHalf4()
    {
    }
    CryHalf4(CryHalf _x, CryHalf _y, CryHalf _z, CryHalf _w)
        : x(_x)
        , y(_y)
        , z(_z)
        , w(_w)
    {
    }
    CryHalf4(const CryHalf* const __restrict pArray)
    {
        x = pArray[0];
        y = pArray[1];
        z = pArray[2];
        w = pArray[3];
    }
    CryHalf4(float _x, float _y, float _z, float _w)
    {
        x = CryConvertFloatToHalf(_x);
        y = CryConvertFloatToHalf(_y);
        z = CryConvertFloatToHalf(_z);
        w = CryConvertFloatToHalf(_w);
    }
    CryHalf4(const float* const __restrict pArray)
    {
        x = CryConvertFloatToHalf(pArray[0]);
        y = CryConvertFloatToHalf(pArray[1]);
        z = CryConvertFloatToHalf(pArray[2]);
        w = CryConvertFloatToHalf(pArray[3]);
    }
    CryHalf4& operator= (const CryHalf4& Half4)
    {
        x = Half4.x;
        y = Half4.y;
        z = Half4.z;
        w = Half4.w;
        return *this;
    }
    bool operator !=(const CryHalf4& rhs) const
    {
        return x != rhs.x || y != rhs.y || z != rhs.z || w != rhs.w;
    }
};
