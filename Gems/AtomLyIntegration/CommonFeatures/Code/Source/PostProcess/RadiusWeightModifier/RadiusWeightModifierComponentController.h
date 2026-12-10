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
#include <AzCore/Component/TransformBus.h>
#include <AtomLyIntegration/CommonFeatures/PostProcess/RadiusWeightModifier/RadiusWeightModifierComponentConfig.h>
#include <AtomLyIntegration/CommonFeatures/PostProcess/PostFxWeightRequestBus.h>

namespace AZ
{
    namespace Render
    {
        class RadiusWeightModifierComponentController final
            : public PostFxWeightRequestBus::Handler
        {
        public:
            friend class EditorRadiusWeightModifierComponent;

            AZ_TYPE_INFO(AZ::Render::RadiusWeightModifierComponentController, "{29565EC9-8DE1-46A5-B20C-328AA6ED23C6}");
            static void Reflect(AZ::ReflectContext* context);
            COMMONFEATURESATOM_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
            COMMONFEATURESATOM_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
            COMMONFEATURESATOM_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);

            RadiusWeightModifierComponentController() = default;
            COMMONFEATURESATOM_API RadiusWeightModifierComponentController(const RadiusWeightModifierComponentConfig& config);

            COMMONFEATURESATOM_API void Activate(EntityId entityId);
            COMMONFEATURESATOM_API void Deactivate();
            COMMONFEATURESATOM_API void SetConfiguration(const RadiusWeightModifierComponentConfig& config);
            const RadiusWeightModifierComponentConfig& GetConfiguration() const { return m_configuration; }
            COMMONFEATURESATOM_API virtual float GetWeightAtPosition(const AZ::Vector3& influencerPosition) const override;
        private:
            AZ_DISABLE_COPY(RadiusWeightModifierComponentController);

            RadiusWeightModifierComponentConfig m_configuration;

            EntityId m_entityId;
        };
    }
}
