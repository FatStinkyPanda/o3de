/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <AtomLyIntegration/CommonFeatures/CommonFeaturesAtomAPI.h>

#include <AzCore/Component/Component.h>

namespace AZ
{
    namespace Render
    {
        class AtomLyIntegrationCommonFeaturesSystemComponent
            : public AZ::Component
        {
        public:
            AZ_COMPONENT(AtomLyIntegrationCommonFeaturesSystemComponent, "{E29DAE7C-BF0F-42A9-9570-037FBB689A0A}");

            COMMONFEATURESATOM_API static void Reflect(AZ::ReflectContext* context);

            COMMONFEATURESATOM_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
            COMMONFEATURESATOM_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
            COMMONFEATURESATOM_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
            COMMONFEATURESATOM_API static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);

        protected:
            ////////////////////////////////////////////////////////////////////////
            // AZ::Component interface implementation
            COMMONFEATURESATOM_API void Init() override;
            COMMONFEATURESATOM_API void Activate() override;
            COMMONFEATURESATOM_API void Deactivate() override;
            ////////////////////////////////////////////////////////////////////////

        };
    } // namespace Render
} // namespace AZ
