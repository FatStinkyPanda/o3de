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

#include <AtomLyIntegration/CommonFeatures/PostProcess/Bloom/BloomBus.h>
#include <AtomLyIntegration/CommonFeatures/PostProcess/Bloom/BloomComponentConfig.h>

#include <Atom/Feature/PostProcess/Bloom/BloomConstants.h>
#include <Atom/Feature/PostProcess/Bloom/BloomSettingsInterface.h>
#include <Atom/Feature/PostProcess/PostProcessSettingsInterface.h>
#include <Atom/Feature/PostProcess/PostProcessFeatureProcessorInterface.h>

namespace AZ
{
    namespace Render
    {
        class BloomComponentController final
            : public BloomRequestBus::Handler
        {
        public:
            friend class EditorBloomComponent;

            AZ_TYPE_INFO(AZ::Render::BloomComponentController, "{502896C1-FF04-4BA7-833B-BA80946FA0DD}");
            static void Reflect(AZ::ReflectContext* context);
            COMMONFEATURESATOM_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
            COMMONFEATURESATOM_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
            COMMONFEATURESATOM_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);

            BloomComponentController() = default;
            COMMONFEATURESATOM_API BloomComponentController(const BloomComponentConfig& config);

            COMMONFEATURESATOM_API void Activate(EntityId entityId);
            COMMONFEATURESATOM_API void Deactivate();
            COMMONFEATURESATOM_API void SetConfiguration(const BloomComponentConfig& config);
            COMMONFEATURESATOM_API const BloomComponentConfig& GetConfiguration() const;

            // Auto-gen function override declarations (functions definitions in .cpp)...
#define AZ_GFX_PARAM_FUNCTION_API COMMONFEATURESATOM_API
#include <Atom/Feature/ParamMacros/StartParamFunctionsOverride.inl>
#include <Atom/Feature/PostProcess/Bloom/BloomParams.inl>
#include <Atom/Feature/ParamMacros/EndParams.inl>

        private:
            AZ_DISABLE_COPY(BloomComponentController);

            COMMONFEATURESATOM_API void OnConfigChanged();

            PostProcessSettingsInterface* m_postProcessInterface = nullptr;
            BloomSettingsInterface* m_settingsInterface = nullptr;
            BloomComponentConfig m_configuration;
            EntityId m_entityId;
        };
    }
}
