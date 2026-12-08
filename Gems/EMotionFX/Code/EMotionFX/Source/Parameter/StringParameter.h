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
    class StringParameter;
    AZ_TYPE_INFO_SPECIALIZE(StringParameter, "{2ADFD165-B5F9-4C6F-977C-2879610B2445}");

    class StringParameter
        : public DefaultValueParameter<AZStd::string, StringParameter>
    {
        using BaseType = DefaultValueParameter<AZStd::string, StringParameter>;
    public:
        AZ_RTTI_NO_TYPE_INFO_DECL_API(EMFX_API);
        AZ_CLASS_ALLOCATOR_DECL_API(EMFX_API)
        StringParameter()
            : BaseType("")
        {
        }

        explicit StringParameter(const AZStd::string& name, const AZStd::string& description = {})
            : BaseType("", name, description)
        {
        }

        StringParameter(const AZStd::string& defaultValue, const AZStd::string& name, const AZStd::string& description = {})
            : BaseType(defaultValue, name, description)
        {
        }

        static void Reflect(AZ::ReflectContext* context);

        EMFX_API const char* GetTypeDisplayName() const override;

        EMFX_API MCore::Attribute* ConstructDefaultValueAsAttribute() const override;
        EMFX_API uint32 GetType() const override;
        EMFX_API bool AssignDefaultValueToAttribute(MCore::Attribute* attribute) const override;

        EMFX_API bool SetDefaultValueFromAttribute(MCore::Attribute* attribute) override;
    };
} // namespace EMotionFX
