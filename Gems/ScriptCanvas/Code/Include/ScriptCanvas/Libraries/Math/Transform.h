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
    namespace TransformFunctions
    {
        using namespace Data;

        SCRIPTCANVAS_API TransformType FromMatrix3x3(Matrix3x3Type source);

        SCRIPTCANVAS_API TransformType FromMatrix3x3AndTranslation(Matrix3x3Type matrix, Vector3Type translation);

        SCRIPTCANVAS_API TransformType FromRotation(QuaternionType rotation);

        SCRIPTCANVAS_API TransformType FromScale(NumberType scale);

        SCRIPTCANVAS_API TransformType FromTranslation(Vector3Type translation);

        SCRIPTCANVAS_API TransformType FromRotationAndTranslation(QuaternionType rotation, Vector3Type translation);

        SCRIPTCANVAS_API TransformType FromRotationScaleAndTranslation(QuaternionType rotation, NumberType scale, Vector3Type translation);

        SCRIPTCANVAS_API Vector3Type GetRight(const TransformType& source, NumberType scale);

        SCRIPTCANVAS_API Vector3Type GetForward(const TransformType& source, NumberType scale);

        SCRIPTCANVAS_API Vector3Type GetUp(const TransformType& source, NumberType scale);

        SCRIPTCANVAS_API Vector3Type GetTranslation(const TransformType& source);

        SCRIPTCANVAS_API BooleanType IsClose(const TransformType& a, const TransformType& b, NumberType tolerance);

        SCRIPTCANVAS_API BooleanType IsFinite(const TransformType& source);

        SCRIPTCANVAS_API BooleanType IsOrthogonal(const TransformType& source, NumberType tolerance);

        SCRIPTCANVAS_API TransformType MultiplyByUniformScale(TransformType source, NumberType scale);

        SCRIPTCANVAS_API Vector3Type MultiplyByVector3(const TransformType& source, const Vector3Type multiplier);

        SCRIPTCANVAS_API Vector4Type MultiplyByVector4(const TransformType& source, const Vector4Type multiplier);

        SCRIPTCANVAS_API TransformType Orthogonalize(const TransformType& source);

        SCRIPTCANVAS_API TransformType RotationXDegrees(NumberType degrees);

        SCRIPTCANVAS_API TransformType RotationYDegrees(NumberType degrees);

        SCRIPTCANVAS_API TransformType RotationZDegrees(NumberType degrees);

        SCRIPTCANVAS_API NumberType ToScale(const TransformType& source);
    } // namespace TransformFunctions
} // namespace ScriptCanvas

#include <Include/ScriptCanvas/Libraries/Math/Transform.generated.h>
