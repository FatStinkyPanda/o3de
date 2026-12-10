/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AtomLyIntegration/CommonFeatures/CommonFeaturesAtomAPI.h>

#include <Atom/Feature/PostProcess/MotionBlur/MotionBlurConstants.h>
#include <Atom/Feature/PostProcess/MotionBlur/MotionBlurSettingsInterface.h>
#include <Atom/Feature/PostProcess/PostProcessFeatureProcessorInterface.h>
#include <Atom/Feature/PostProcess/PostProcessSettingsInterface.h>

#include <AtomLyIntegration/CommonFeatures/PostProcess/MotionBlur/MotionBlurBus.h>
#include <AtomLyIntegration/CommonFeatures/PostProcess/MotionBlur/MotionBlurComponentConfig.h>

#include <AzCore/Component/Component.h>
#include <AzCore/Component/TransformBus.h>


namespace AZ
{
    namespace Render
    {
        class MotionBlurComponentController final : public MotionBlurRequestBus::Handler
        {
        public:
            friend class EditorMotionBlurComponent;

            AZ_TYPE_INFO(AZ::Render::MotionBlurComponentController, "{36B8A2D0-A113-4C8D-B567-AE9F314E03F9}");
            static void Reflect(AZ::ReflectContext* context);
            COMMONFEATURESATOM_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
            COMMONFEATURESATOM_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
            COMMONFEATURESATOM_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);

            MotionBlurComponentController() = default;
            COMMONFEATURESATOM_API MotionBlurComponentController(const MotionBlurComponentConfig& config);

            COMMONFEATURESATOM_API void Activate(EntityId entityId);
            COMMONFEATURESATOM_API void Deactivate();
            COMMONFEATURESATOM_API void SetConfiguration(const MotionBlurComponentConfig& config);
            COMMONFEATURESATOM_API const MotionBlurComponentConfig& GetConfiguration() const;

            // Auto-gen function override declarations (functions definitions in .cpp)...
#define AZ_GFX_PARAM_FUNCTION_API COMMONFEATURESATOM_API
#include <Atom/Feature/ParamMacros/StartParamFunctionsOverride.inl>
#include <Atom/Feature/PostProcess/MotionBlur/MotionBlurParams.inl>
#include <Atom/Feature/ParamMacros/EndParams.inl>

        private:
            AZ_DISABLE_COPY(MotionBlurComponentController);

            COMMONFEATURESATOM_API void OnConfigChanged();

            PostProcessSettingsInterface* m_postProcessInterface = nullptr;
            MotionBlurSettingsInterface* m_settingsInterface = nullptr;
            MotionBlurComponentConfig m_configuration;
            EntityId m_entityId;
        };
    } // namespace Render
} // namespace AZ
