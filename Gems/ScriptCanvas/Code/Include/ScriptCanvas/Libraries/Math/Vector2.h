/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <ScriptCanvas/ScriptCanvasAPI.h>

#include <AzCore/std/tuple.h>
#include <ScriptCanvas/Data/NumericData.h>


namespace ScriptCanvas
{
    namespace Vector2Functions
    {
        using namespace Data;

        SCRIPTCANVAS_API Vector2Type Absolute(const Vector2Type source);

        SCRIPTCANVAS_API Vector2Type Angle(NumberType angle);

        SCRIPTCANVAS_API Vector2Type Clamp(const Vector2Type source, const Vector2Type min, const Vector2Type max);

        SCRIPTCANVAS_API NumberType Distance(const Vector2Type a, const Vector2Type b);

        SCRIPTCANVAS_API NumberType DistanceSquared(const Vector2Type a, const Vector2Type b);

        SCRIPTCANVAS_API NumberType Dot(const Vector2Type lhs, const Vector2Type rhs);

        SCRIPTCANVAS_API Vector2Type FromValues(NumberType x, NumberType y);

        SCRIPTCANVAS_API NumberType GetElement(const Vector2Type source, const NumberType index);

        SCRIPTCANVAS_API BooleanType IsClose(const Vector2Type a, const Vector2Type b, NumberType tolerance);

        SCRIPTCANVAS_API BooleanType IsFinite(const Vector2Type source);

        SCRIPTCANVAS_API BooleanType IsNormalized(const Vector2Type source, NumberType tolerance);

        SCRIPTCANVAS_API BooleanType IsZero(const Vector2Type source, NumberType tolerance);

        SCRIPTCANVAS_API NumberType Length(const Vector2Type source);

        SCRIPTCANVAS_API NumberType LengthSquared(const Vector2Type source);

        SCRIPTCANVAS_API Vector2Type Lerp(const Vector2Type& from, const Vector2Type& to, NumberType t);

        SCRIPTCANVAS_API Vector2Type Max(const Vector2Type a, const Vector2Type b);

        SCRIPTCANVAS_API Vector2Type Min(const Vector2Type a, const Vector2Type b);

        SCRIPTCANVAS_API Vector2Type SetX(Vector2Type source, NumberType value);

        SCRIPTCANVAS_API Vector2Type SetY(Vector2Type source, NumberType value);

        SCRIPTCANVAS_API Vector2Type MultiplyByNumber(const Vector2Type source, const NumberType multiplier);

        SCRIPTCANVAS_API Vector2Type Negate(const Vector2Type source);

        SCRIPTCANVAS_API Vector2Type Normalize(const Vector2Type source);

        SCRIPTCANVAS_API Vector2Type Project(Vector2Type a, const Vector2Type b);

        SCRIPTCANVAS_API Vector2Type Slerp(const Vector2Type from, const Vector2Type to, const NumberType t);

        AZStd::tuple<Vector2Type, Vector2Type> SmoothCriticallyDamped(
            Vector2Type from, Vector2Type rate, const NumberType deltaTime, const Vector2Type target, const NumberType smoothTime);

        Vector2Type SmoothStep(const Vector2Type& from, const Vector2Type& to, NumberType t);

        SCRIPTCANVAS_API Vector2Type ToPerpendicular(const Vector2Type source);

        SCRIPTCANVAS_API AZStd::tuple<Vector2Type, NumberType> DirectionTo(const Vector2Type from, const Vector2Type to, NumberType optionalScale = 1.f);
    } // namespace Vector2Functions
} // namespace ScriptCanvas

#include <Include/ScriptCanvas/Libraries/Math/Vector2.generated.h>
