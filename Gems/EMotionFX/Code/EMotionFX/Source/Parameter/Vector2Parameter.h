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
#include <AzCore/Math/Vector2.h>

namespace EMotionFX
{
    class Vector2Parameter;
    AZ_TYPE_INFO_SPECIALIZE(Vector2Parameter, "{4133BFD5-81F3-4CBC-AA9B-28CF0C1439E0}");

    class Vector2Parameter
        : public RangedValueParameter<AZ::Vector2, Vector2Parameter>
    {
        using BaseType = RangedValueParameter<AZ::Vector2, Vector2Parameter>;
    public:
        AZ_RTTI_NO_TYPE_INFO_DECL_API(EMFX_API);
        AZ_CLASS_ALLOCATOR_DECL_API(EMFX_API)

        Vector2Parameter()
            : BaseType(
                AZ::Vector2(0.0f, 0.0f),
                AZ::Vector2(-1000.0f, -1000.0f),
                AZ::Vector2(1000.0f, 1000.0f),
                false,
                false
            )
        {
        }

        static void Reflect(AZ::ReflectContext* context);

        EMFX_API const char* GetTypeDisplayName() const override;

        EMFX_API MCore::Attribute* ConstructDefaultValueAsAttribute() const override;
        EMFX_API uint32 GetType() const override;
        EMFX_API bool AssignDefaultValueToAttribute(MCore::Attribute* attribute) const override;

        EMFX_API bool SetDefaultValueFromAttribute(MCore::Attribute* attribute) override;
        EMFX_API bool SetMinValueFromAttribute(MCore::Attribute* attribute) override;
        EMFX_API bool SetMaxValueFromAttribute(MCore::Attribute* attribute) override;
        
        EMFX_API static AZ::Vector2 GetUnboundedMinValue();
        EMFX_API static AZ::Vector2 GetUnboundedMaxValue();
    };
}
