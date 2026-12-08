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
    namespace Vector3Functions
    {
        using namespace Data;

        SCRIPTCANVAS_API Vector3Type Absolute(const Vector3Type source);

        SCRIPTCANVAS_API AZStd::tuple<Vector3Type, Vector3Type> BuildTangentBasis(Vector3Type source);

        SCRIPTCANVAS_API Vector3Type Clamp(const Vector3Type source, const Vector3Type min, const Vector3Type max);

        SCRIPTCANVAS_API Vector3Type Cross(const Vector3Type lhs, const Vector3Type rhs);

        SCRIPTCANVAS_API NumberType Distance(const Vector3Type a, const Vector3Type b);

        SCRIPTCANVAS_API NumberType DistanceSquared(const Vector3Type a, const Vector3Type b);

        SCRIPTCANVAS_API NumberType Dot(const Vector3Type lhs, const Vector3Type rhs);

        SCRIPTCANVAS_API Vector3Type FromValues(NumberType x, NumberType y, NumberType z);

        SCRIPTCANVAS_API NumberType GetElement(const Vector3Type source, const NumberType index);

        SCRIPTCANVAS_API BooleanType IsClose(const Vector3Type a, const Vector3Type b, NumberType tolerance);

        SCRIPTCANVAS_API BooleanType IsFinite(const Vector3Type source);

        SCRIPTCANVAS_API BooleanType IsNormalized(const Vector3Type source, NumberType tolerance);

        SCRIPTCANVAS_API BooleanType IsPerpendicular(const Vector3Type a, const Vector3Type b, NumberType tolerance);

        SCRIPTCANVAS_API BooleanType IsZero(const Vector3Type source, NumberType tolerance);

        SCRIPTCANVAS_API NumberType Length(const Vector3Type source);

        SCRIPTCANVAS_API NumberType LengthReciprocal(const Vector3Type source);

        SCRIPTCANVAS_API NumberType LengthSquared(const Vector3Type source);

        SCRIPTCANVAS_API Vector3Type Lerp(const Vector3Type& from, const Vector3Type& to, NumberType t);

        SCRIPTCANVAS_API Vector3Type Max(const Vector3Type a, const Vector3Type b);

        SCRIPTCANVAS_API Vector3Type Min(const Vector3Type a, const Vector3Type b);

        SCRIPTCANVAS_API Vector3Type SetX(Vector3Type source, NumberType value);

        SCRIPTCANVAS_API Vector3Type SetY(Vector3Type source, NumberType value);

        SCRIPTCANVAS_API Vector3Type SetZ(Vector3Type source, NumberType value);

        SCRIPTCANVAS_API Vector3Type MultiplyByNumber(const Vector3Type source, const NumberType multiplier);

        SCRIPTCANVAS_API Vector3Type Negate(const Vector3Type source);

        SCRIPTCANVAS_API Vector3Type Normalize(const Vector3Type source);

        SCRIPTCANVAS_API Vector3Type Project(Vector3Type a, const Vector3Type b);

        SCRIPTCANVAS_API Vector3Type Reciprocal(const Vector3Type source);

        SCRIPTCANVAS_API Vector3Type Slerp(const Vector3Type from, const Vector3Type to, const NumberType t);

        AZStd::tuple<Vector3Type, Vector3Type> SmoothCriticallyDamped(
            Vector3Type from, Vector3Type rate, const NumberType deltaTime, const Vector3Type target, const NumberType smoothTime);

        Vector3Type SmoothStep(const Vector3Type& from, const Vector3Type& to, NumberType t);

        SCRIPTCANVAS_API AZStd::tuple<Vector3Type, NumberType> DirectionTo(const Vector3Type from, const Vector3Type to, NumberType optionalScale = 1.f);
    } // namespace Vector3Functions
} // namespace ScriptCanvas

#include <Include/ScriptCanvas/Libraries/Math/Vector3.generated.h>
