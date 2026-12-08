/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <EMotionFX/Source/EMotionFXConfig.h>

#include "DefaultValueParameter.h"

namespace EMotionFX
{
    class BoolParameter;
    AZ_TYPE_INFO_SPECIALIZE(BoolParameter, "{1057BEFA-09A8-4B13-93CD-614BACF18106}");

    class BoolParameter 
        : public DefaultValueParameter<bool, BoolParameter>
    {
        using BaseType = DefaultValueParameter<bool, BoolParameter>;
    public:
        AZ_RTTI_NO_TYPE_INFO_DECL_API(EMFX_API)
        AZ_CLASS_ALLOCATOR_DECL_API(EMFX_API)

        BoolParameter()
            : BaseType(false)
        {
        }

        explicit BoolParameter(const AZStd::string& name, const AZStd::string& description = {})
            : BaseType(false, name, description)
        {
        }

        BoolParameter(bool defaultValue, const AZStd::string& name, const AZStd::string& description = {})
            : BaseType(defaultValue, name, description)
        {
        }

        EMFX_API const char* GetTypeDisplayName() const override;

        static void Reflect(AZ::ReflectContext* context);

        EMFX_API MCore::Attribute* ConstructDefaultValueAsAttribute() const override;
        EMFX_API uint32 GetType() const override;
        EMFX_API bool AssignDefaultValueToAttribute(MCore::Attribute* attribute) const override;

        EMFX_API bool SetDefaultValueFromAttribute(MCore::Attribute* attribute) override;
    };
} 
