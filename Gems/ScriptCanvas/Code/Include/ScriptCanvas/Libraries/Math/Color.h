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
    namespace ColorFunctions
    {
        using namespace Data;

        SCRIPTCANVAS_API NumberType Dot(ColorType a, ColorType b);
        SCRIPTCANVAS_API NumberType Dot3(ColorType a, ColorType b);
        SCRIPTCANVAS_API ColorType FromValues(NumberType r, NumberType g, NumberType b, NumberType a);
        SCRIPTCANVAS_API ColorType FromVector3(Vector3Type source);
        SCRIPTCANVAS_API ColorType FromVector3AndNumber(Vector3Type RGB, NumberType A);
        SCRIPTCANVAS_API ColorType GammaToLinear(ColorType source);
        SCRIPTCANVAS_API BooleanType IsClose(ColorType a, ColorType b, NumberType tolerance);
        SCRIPTCANVAS_API BooleanType IsZero(ColorType source, NumberType tolerance);
        SCRIPTCANVAS_API ColorType LinearToGamma(ColorType source);
        SCRIPTCANVAS_API ColorType MultiplyByNumber(ColorType source, NumberType multiplier);
        SCRIPTCANVAS_API ColorType One();
    } // namespace ColorFunctions
} // namespace ScriptCanvas

#include <Include/ScriptCanvas/Libraries/Math/Color.generated.h>
