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
    class IntParameter;
    AZ_TYPE_INFO_SPECIALIZE(IntParameter , "{8F1C1579-E6B7-4CD0-8ABB-0250A131CF6C}");

    class IntParameter 
        : public RangedValueParameter<int, IntParameter>
    {
        using BaseType = RangedValueParameter<int, IntParameter>;
    public:
        AZ_RTTI_NO_TYPE_INFO_DECL_API(EMFX_API);
        AZ_CLASS_ALLOCATOR_DECL_API(EMFX_API)

        IntParameter()
            : BaseType(0, -1000, 1000)
        {
        }

        static void Reflect(AZ::ReflectContext* context);
        
        EMFX_API MCore::Attribute* ConstructDefaultValueAsAttribute() const override;
        EMFX_API uint32 GetType() const override;
        EMFX_API bool AssignDefaultValueToAttribute(MCore::Attribute* attribute) const override;

        EMFX_API bool SetDefaultValueFromAttribute(MCore::Attribute* attribute) override;
        EMFX_API bool SetMinValueFromAttribute(MCore::Attribute* attribute) override;
        EMFX_API bool SetMaxValueFromAttribute(MCore::Attribute* attribute) override;

        EMFX_API static int GetUnboundedMinValue();
        EMFX_API static int GetUnboundedMaxValue();
    };
} 
