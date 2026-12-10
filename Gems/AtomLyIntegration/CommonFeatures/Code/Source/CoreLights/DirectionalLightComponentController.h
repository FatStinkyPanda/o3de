/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AtomLyIntegration/CommonFeatures/CommonFeaturesAtomAPI.h>

#include <Atom/Feature/CoreLights/DirectionalLightFeatureProcessorInterface.h>
#include <AtomLyIntegration/CommonFeatures/CoreLights/DirectionalLightBus.h>
#include <AtomLyIntegration/CommonFeatures/CoreLights/DirectionalLightComponentConfig.h>
#include <AzCore/Component/Component.h>
#include <AzCore/Component/TickBus.h>
#include <AzCore/Component/TransformBus.h>
#include <AzFramework/Components/CameraBus.h>

namespace AZ
{
    namespace Render
    {
        class EditorDirectionalLightComponent;

        class DirectionalLightComponentController final
            : public DirectionalLightRequestBus::Handler
            , public TickBus::Handler
            , TransformNotificationBus::MultiHandler
            , Camera::CameraNotificationBus::Handler
        {
        public:
            friend class EditorDirectionaLightComponent;

            AZ_TYPE_INFO(AZ::Render::DirectionalLightComponentController, "60A9DFF4-6A05-4D83-81BD-13ADEB95B29C");
            static void Reflect(ReflectContext* context);
            COMMONFEATURESATOM_API static void GetDependentServices(ComponentDescriptor::DependencyArrayType& dependent);
            COMMONFEATURESATOM_API static void GetProvidedServices(ComponentDescriptor::DependencyArrayType& provided);
            COMMONFEATURESATOM_API static void GetIncompatibleServices(ComponentDescriptor::DependencyArrayType& incompatible);

            DirectionalLightComponentController() = default;
            COMMONFEATURESATOM_API DirectionalLightComponentController(const DirectionalLightComponentConfig& config);
            virtual ~DirectionalLightComponentController() = default;

            COMMONFEATURESATOM_API void Activate(EntityId entityId);
            COMMONFEATURESATOM_API void Deactivate();
            COMMONFEATURESATOM_API void SetConfiguration(const DirectionalLightComponentConfig& config);
            COMMONFEATURESATOM_API const DirectionalLightComponentConfig& GetConfiguration() const;

            // DirectionalLightRequestBus::Handler overrides...
            COMMONFEATURESATOM_API const Color& GetColor() const override;
            COMMONFEATURESATOM_API void SetColor(const Color& color) override;
            COMMONFEATURESATOM_API float GetIntensity() const override;
            COMMONFEATURESATOM_API PhotometricUnit GetIntensityMode() const override;
            COMMONFEATURESATOM_API void SetIntensityMode(PhotometricUnit unit) override;
            COMMONFEATURESATOM_API void SetIntensity(float intensity, PhotometricUnit unit) override;
            COMMONFEATURESATOM_API void SetIntensity(float intensity) override;
            COMMONFEATURESATOM_API float GetAngularDiameter() const override;
            COMMONFEATURESATOM_API void SetAngularDiameter(float angularDiameter) override;
            COMMONFEATURESATOM_API void SetShadowEnabled(bool enable) override;
            COMMONFEATURESATOM_API bool GetShadowEnabled() const override;
            COMMONFEATURESATOM_API ShadowmapSize GetShadowmapSize() const override;
            COMMONFEATURESATOM_API void SetShadowmapSize(ShadowmapSize size) override;
            COMMONFEATURESATOM_API uint32_t GetCascadeCount() const override;
            COMMONFEATURESATOM_API void SetCascadeCount(uint32_t cascadeCount) override;
            COMMONFEATURESATOM_API float GetShadowmapFrustumSplitSchemeRatio() const override;
            COMMONFEATURESATOM_API void SetShadowmapFrustumSplitSchemeRatio(float ratio) override;
            COMMONFEATURESATOM_API const Vector4& GetCascadeFarDepth() override;
            COMMONFEATURESATOM_API void SetCascadeFarDepth(const Vector4& farDepth) override;
            COMMONFEATURESATOM_API bool GetShadowmapFrustumSplitAutomatic() const override;
            COMMONFEATURESATOM_API void SetShadowmapFrustumSplitAutomatic(bool isAutomatic) override;
            COMMONFEATURESATOM_API EntityId GetCameraEntityId() const override;
            COMMONFEATURESATOM_API void SetCameraEntityId(EntityId entityId) override;
            COMMONFEATURESATOM_API float GetShadowFarClipDistance() const override;
            COMMONFEATURESATOM_API void SetShadowFarClipDistance(float farDist) override;
            COMMONFEATURESATOM_API float GetGroundHeight() const override;
            COMMONFEATURESATOM_API void SetGroundHeight(float groundHeight) override;
            COMMONFEATURESATOM_API bool GetViewFrustumCorrectionEnabled() const override;
            COMMONFEATURESATOM_API void SetViewFrustumCorrectionEnabled(bool enabled) override;
            COMMONFEATURESATOM_API bool GetDebugColoringEnabled() const override;
            COMMONFEATURESATOM_API void SetDebugColoringEnabled(bool enabled) override;
            COMMONFEATURESATOM_API ShadowFilterMethod GetShadowFilterMethod() const override;
            COMMONFEATURESATOM_API void SetShadowFilterMethod(ShadowFilterMethod method) override;
            COMMONFEATURESATOM_API uint32_t GetFilteringSampleCount() const override;
            COMMONFEATURESATOM_API void SetFilteringSampleCount(uint32_t count) override;
            COMMONFEATURESATOM_API bool GetShadowReceiverPlaneBiasEnabled() const override;
            COMMONFEATURESATOM_API void SetShadowReceiverPlaneBiasEnabled(bool enable) override;
            COMMONFEATURESATOM_API float GetShadowBias() const override;
            COMMONFEATURESATOM_API void SetShadowBias(float bias) override;
            COMMONFEATURESATOM_API float GetNormalShadowBias() const override;
            COMMONFEATURESATOM_API void SetNormalShadowBias(float bias) override;            
            COMMONFEATURESATOM_API bool GetCascadeBlendingEnabled() const override;
            COMMONFEATURESATOM_API void SetCascadeBlendingEnabled(bool enable) override;
            void SetFullscreenBlurEnabled(bool enable);
            void SetFullscreenBlurConstFalloff(float blurConstFalloff);
            void SetFullscreenBlurDepthFalloffStrength(float blurDepthFalloffStrength);
            COMMONFEATURESATOM_API bool GetAffectsGI() const override;
            COMMONFEATURESATOM_API void SetAffectsGI(bool affectsGI) override;
            COMMONFEATURESATOM_API float GetAffectsGIFactor() const override;
            COMMONFEATURESATOM_API void SetAffectsGIFactor(float affectsGIFactor) override;
            COMMONFEATURESATOM_API void BindConfigurationChangedEventHandler(DirectionalLightConfigurationChangedEvent::Handler& configurationChangedHandler) override;
            COMMONFEATURESATOM_API uint32_t GetLightingChannelMask() const override;
            COMMONFEATURESATOM_API void SetLightingChannelMask(const uint32_t mask) override;

        private:
            friend class EditorDirectionalLightComponent;

            // TickBus::Handler overrides...
            COMMONFEATURESATOM_API void OnTick(float deltaTime, ScriptTimePoint time) override;

            // TransformNotificationBus::MultiHandler overrides...
            COMMONFEATURESATOM_API void OnTransformChanged(const Transform& /*local*/, const Transform& /*world*/) override;

            // Camera::CameraNotificationBus::Handler overrides...
            COMMONFEATURESATOM_API void OnCameraAdded(const AZ::EntityId& cameraId) override;
            COMMONFEATURESATOM_API void OnCameraRemoved(const AZ::EntityId& cameraId) override;

            //! This apply the contents of m_configuration to the light.
            void ApplyConfiguration();

            //! This returns the configuration of camera.
            Camera::Configuration GetCameraConfiguration() const;

            //! This updates the current camera transform.
            //! The camera transform defines the camera view frustum.
            void UpdateCameraTransform();

            //! This updates the current directional light transform.
            void UpdateLightTransform();

            //! Updates current directional light color and intensity.
            void ColorIntensityChanged();

            //! Updates light channel mask.
            void LightingChannelMaskChanged();

            DirectionalLightComponentConfig m_configuration;
            EntityId m_entityId{ EntityId::InvalidEntityId };
            Transform m_lastCameraTransform = Transform::CreateTranslation(AZ::Vector3(std::numeric_limits<float>::max()));

            PhotometricValue m_photometricValue;

            DirectionalLightFeatureProcessorInterface* m_featureProcessor = nullptr;
            DirectionalLightFeatureProcessorInterface::LightHandle m_lightHandle;

            //! Event used to signal when at least one of the properties changes.
            DirectionalLightConfigurationChangedEvent m_configurationChangedEvent;
        };

    } // namespace Render
} // namespace AZ
