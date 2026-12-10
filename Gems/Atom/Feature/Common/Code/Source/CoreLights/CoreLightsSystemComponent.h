/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <Atom/Feature/Base.h>

#include <AzCore/Component/Component.h>
#include <CoreLights/LtcCommon.h>

namespace AZ
{
    namespace Render
    {
        class CoreLightsSystemComponent
            : public Component
        {
        public:
            AZ_COMPONENT(CoreLightsSystemComponent, "{40EF99C6-3CA1-4F31-89FB-8E4447A3241F}");

            ATOM_FEATURE_COMMON_API static void Reflect(ReflectContext* context);

            ATOM_FEATURE_COMMON_API static void GetProvidedServices(ComponentDescriptor::DependencyArrayType& provided);
            ATOM_FEATURE_COMMON_API static void GetIncompatibleServices(ComponentDescriptor::DependencyArrayType& incompatible);
            ATOM_FEATURE_COMMON_API static void GetRequiredServices(ComponentDescriptor::DependencyArrayType& required);

        protected:
        
            // Component overrides ...
            ATOM_FEATURE_COMMON_API void Init() override;
            ATOM_FEATURE_COMMON_API void Activate() override;
            ATOM_FEATURE_COMMON_API void Deactivate() override;

           AZStd::unique_ptr<LtcCommon> m_ltcCommonInterface;
        };
    } // namespace Render
} // namespace AZ
