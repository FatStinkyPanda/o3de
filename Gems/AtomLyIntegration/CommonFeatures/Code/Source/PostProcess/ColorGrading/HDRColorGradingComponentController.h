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
#include <AtomLyIntegration/CommonFeatures/PostProcess/ColorGrading/HDRColorGradingComponentConfig.h>
#include <AtomLyIntegration/CommonFeatures/PostProcess/ColorGrading/HDRColorGradingBus.h>

#include <Atom/Feature/PostProcess/ColorGrading/HDRColorGradingSettingsInterface.h>
#include <Atom/Feature/PostProcess/PostProcessFeatureProcessorInterface.h>
#include <Atom/Feature/PostProcess/PostProcessSettingsInterface.h>

namespace AZ
{
    namespace Render
    {
        class HDRColorGradingComponentController final
            : public HDRColorGradingRequestBus::Handler
        {
        public:
            friend class EditorHDRColorGradingComponent;

            AZ_TYPE_INFO(AZ::Render::HDRColorGradingComponentController, "{CA1D635C-64E9-42C7-A8E0-36C6B825B15D}");
            static void Reflect(AZ::ReflectContext* context);
            COMMONFEATURESATOM_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
            COMMONFEATURESATOM_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
            COMMONFEATURESATOM_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);

            HDRColorGradingComponentController() = default;
            COMMONFEATURESATOM_API HDRColorGradingComponentController(const HDRColorGradingComponentConfig& config);

            COMMONFEATURESATOM_API void Activate(EntityId entityId);
            COMMONFEATURESATOM_API void Deactivate();
            COMMONFEATURESATOM_API void SetConfiguration(const HDRColorGradingComponentConfig& config);
            COMMONFEATURESATOM_API const HDRColorGradingComponentConfig& GetConfiguration() const;

            // Auto-gen function override declarations (functions definitions in .cpp)...
#define AZ_GFX_PARAM_FUNCTION_API COMMONFEATURESATOM_API
#include <Atom/Feature/ParamMacros/StartParamFunctionsOverride.inl>
#include <Atom/Feature/PostProcess/ColorGrading/HDRColorGradingParams.inl>
#include <Atom/Feature/ParamMacros/EndParams.inl>

        private:
            AZ_DISABLE_COPY(HDRColorGradingComponentController);

            COMMONFEATURESATOM_API void OnConfigChanged();

            PostProcessSettingsInterface* m_postProcessInterface = nullptr;
            HDRColorGradingSettingsInterface* m_settingsInterface = nullptr;
            HDRColorGradingComponentConfig m_configuration;
            EntityId m_entityId;
        };
    } // namespace Render
} // namespace AZ
