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

#include <AtomLyIntegration/CommonFeatures/PostProcess/DisplayMapper/DisplayMapperComponentConfig.h>
#include <AtomLyIntegration/CommonFeatures/PostProcess/DisplayMapper/DisplayMapperComponentBus.h>

#include <Atom/Feature/PostProcess/PostProcessSettingsInterface.h>
#include <Atom/Feature/PostProcess/PostProcessFeatureProcessorInterface.h>

namespace AZ
{
    namespace Render
    {
        struct AcesParameterOverrides;

        class DisplayMapperComponentController final
            : DisplayMapperComponentRequestBus::Handler
        {
        public:
            friend class EditorDisplayMapperComponent;

            AZ_TYPE_INFO(AZ::Render::DisplayMapperComponentController, "{85E5AE10-68AD-462D-B389-B8748BB1A19C}");
            static void Reflect(AZ::ReflectContext* context);
            COMMONFEATURESATOM_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
            COMMONFEATURESATOM_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
            COMMONFEATURESATOM_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);

            DisplayMapperComponentController() = default;
            COMMONFEATURESATOM_API DisplayMapperComponentController(const DisplayMapperComponentConfig& config);

            COMMONFEATURESATOM_API void Activate(EntityId entityId);
            COMMONFEATURESATOM_API void Deactivate();
            COMMONFEATURESATOM_API void SetConfiguration(const DisplayMapperComponentConfig& config);
            COMMONFEATURESATOM_API const DisplayMapperComponentConfig& GetConfiguration() const;

            //! DisplayMapperComponentRequestBus::Handler overrides...
            COMMONFEATURESATOM_API void LoadPreset(OutputDeviceTransformType preset) override;
            COMMONFEATURESATOM_API void SetDisplayMapperOperationType(DisplayMapperOperationType displayMapperOperationType) override;
            COMMONFEATURESATOM_API DisplayMapperOperationType GetDisplayMapperOperationType() const override;
            COMMONFEATURESATOM_API void SetAcesParameterOverrides(const AcesParameterOverrides& parameterOverrides) override;
            COMMONFEATURESATOM_API const AcesParameterOverrides& GetAcesParameterOverrides() const override;
            COMMONFEATURESATOM_API void SetOverrideAcesParameters(bool value) override;
            COMMONFEATURESATOM_API bool GetOverrideAcesParameters() const override;
            COMMONFEATURESATOM_API void SetAlterSurround(bool value) override;
            COMMONFEATURESATOM_API bool GetAlterSurround() const override;
            COMMONFEATURESATOM_API void SetApplyDesaturation(bool value) override;
            COMMONFEATURESATOM_API bool GetApplyDesaturation() const override;
            COMMONFEATURESATOM_API void SetApplyCATD60toD65(bool value) override;
            COMMONFEATURESATOM_API bool GetApplyCATD60toD65() const override;
            COMMONFEATURESATOM_API void SetCinemaLimitsBlack(float value) override;
            COMMONFEATURESATOM_API float GetCinemaLimitsBlack() const override;
            COMMONFEATURESATOM_API void SetCinemaLimitsWhite(float value) override;
            COMMONFEATURESATOM_API float GetCinemaLimitsWhite() const override;
            COMMONFEATURESATOM_API void SetMinPoint(float value) override;
            COMMONFEATURESATOM_API float GetMinPoint() const override;
            COMMONFEATURESATOM_API void SetMidPoint(float value) override;
            COMMONFEATURESATOM_API float GetMidPoint() const override;
            COMMONFEATURESATOM_API void SetMaxPoint(float value) override;
            COMMONFEATURESATOM_API float GetMaxPoint() const override;
            COMMONFEATURESATOM_API void SetSurroundGamma(float value) override;
            COMMONFEATURESATOM_API float GetSurroundGamma() const override;
            COMMONFEATURESATOM_API void SetGamma(float value) override;
            COMMONFEATURESATOM_API float GetGamma() const override;

        private:
            AZ_DISABLE_COPY(DisplayMapperComponentController);

            COMMONFEATURESATOM_API void OnConfigChanged();

            PostProcessSettingsInterface* m_postProcessInterface = nullptr;
            DisplayMapperComponentConfig m_configuration;
            EntityId m_entityId;
        };
    }
}
