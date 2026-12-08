/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <ScriptCanvas/ScriptCanvasAPI.h>

#include <ScriptCanvas/Data/NumericData.h>

namespace ScriptCanvas
{
    namespace QuaternionFunctions
    {
        using namespace Data;

        SCRIPTCANVAS_API QuaternionType Conjugate(QuaternionType source);

        SCRIPTCANVAS_API QuaternionType ConvertTransformToRotation(const TransformType& transform);

        SCRIPTCANVAS_API NumberType Dot(QuaternionType a, QuaternionType b);

        SCRIPTCANVAS_API QuaternionType FromAxisAngleDegrees(Vector3Type axis, NumberType degrees);

        SCRIPTCANVAS_API QuaternionType FromMatrix3x3(const Matrix3x3Type& source);

        SCRIPTCANVAS_API QuaternionType FromMatrix4x4(const Matrix4x4Type& source);

        SCRIPTCANVAS_API QuaternionType FromTransform(const TransformType& source);

        SCRIPTCANVAS_API QuaternionType InvertFull(QuaternionType source);

        SCRIPTCANVAS_API BooleanType IsClose(QuaternionType a, QuaternionType b, NumberType tolerance);

        SCRIPTCANVAS_API BooleanType IsFinite(QuaternionType a);

        SCRIPTCANVAS_API BooleanType IsIdentity(QuaternionType source, NumberType tolerance);

        SCRIPTCANVAS_API BooleanType IsZero(QuaternionType source, NumberType tolerance);

        SCRIPTCANVAS_API NumberType LengthReciprocal(QuaternionType source);

        SCRIPTCANVAS_API NumberType LengthSquared(QuaternionType source);

        SCRIPTCANVAS_API QuaternionType Lerp(QuaternionType a, QuaternionType b, NumberType t);

        SCRIPTCANVAS_API QuaternionType MultiplyByNumber(QuaternionType source, NumberType multiplier);

        SCRIPTCANVAS_API QuaternionType Negate(QuaternionType source);

        SCRIPTCANVAS_API QuaternionType Normalize(QuaternionType source);

        SCRIPTCANVAS_API QuaternionType RotationXDegrees(NumberType degrees);

        SCRIPTCANVAS_API QuaternionType RotationYDegrees(NumberType degrees);

        SCRIPTCANVAS_API QuaternionType RotationZDegrees(NumberType degrees);

        QuaternionType ShortestArc(Vector3Type from, Vector3Type to);

        QuaternionType Slerp(QuaternionType a, QuaternionType b, NumberType t);

        QuaternionType Squad(QuaternionType from, QuaternionType to, QuaternionType in, QuaternionType out, NumberType t);

        AZStd::tuple<QuaternionType, QuaternionType> SmoothCriticallyDamped(
            QuaternionType from, QuaternionType rate, const NumberType deltaTime, const QuaternionType target, const NumberType smoothTime);

        QuaternionType SmoothStep(QuaternionType a, QuaternionType b, NumberType t);

        SCRIPTCANVAS_API NumberType ToAngleDegrees(QuaternionType source);

        SCRIPTCANVAS_API QuaternionType CreateFromEulerAngles(NumberType pitch, NumberType roll, NumberType yaw);

        QuaternionType CreateFromValues(NumberType x, NumberType y, NumberType z, NumberType w);

        SCRIPTCANVAS_API Vector3Type RotateVector3(QuaternionType source, Vector3Type vector3);
    } // namespace QuaternionFunctions
} // namespace ScriptCanvas

#include <Include/ScriptCanvas/Libraries/Math/Quaternion.generated.h>
