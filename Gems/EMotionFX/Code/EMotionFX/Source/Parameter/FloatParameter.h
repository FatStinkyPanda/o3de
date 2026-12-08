/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <EMotionFX/Source/EMotionFXConfig.h>

#include "RangedValueParameter.h"

namespace EMotionFX
{
    class FloatParameter;
    AZ_TYPE_INFO_SPECIALIZE(FloatParameter, "{0F0B8531-0B07-4D9B-A8AC-3A32D15E8762}");

    class FloatParameter 
        : public RangedValueParameter<float, FloatParameter>
    {
        using BaseType = RangedValueParameter<float, FloatParameter>;
    public:
        AZ_RTTI_NO_TYPE_INFO_DECL_API(EMFX_API)
        AZ_CLASS_ALLOCATOR_DECL_API(EMFX_API)

        FloatParameter()
            : BaseType(0.0f, 0.0f, 1.0f)
        {
        }

        explicit FloatParameter(AZStd::string name, AZStd::string description = {})
            : BaseType(0.0f, 0.0f, 1.0f, true, true, AZStd::move(name), AZStd::move(description))
        {
        }

        static void Reflect(AZ::ReflectContext* context);

        EMFX_API MCore::Attribute* ConstructDefaultValueAsAttribute() const override;
        EMFX_API uint32 GetType() const override;
        EMFX_API bool AssignDefaultValueToAttribute(MCore::Attribute* attribute) const override;

        EMFX_API bool SetDefaultValueFromAttribute(MCore::Attribute* attribute) override;
        EMFX_API bool SetMinValueFromAttribute(MCore::Attribute* attribute) override;
        EMFX_API bool SetMaxValueFromAttribute(MCore::Attribute* attribute) override;

        EMFX_API static float GetUnboundedMinValue();
        EMFX_API static float GetUnboundedMaxValue();
    };
} 
