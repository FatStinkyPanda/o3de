/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AtomLyIntegration/CommonFeatures/CommonFeaturesAtomAPI.h>

#include <AzCore/Component/EntityBus.h>
#include <AzCore/Component/Component.h>
#include <AzCore/Component/TransformBus.h>
#include <AzCore/Math/Color.h>

#include <AzFramework/Entity/EntityDebugDisplayBus.h>

#include <AtomLyIntegration/CommonFeatures/CoreLights/AreaLightBus.h>
#include <AtomLyIntegration/CommonFeatures/CoreLights/AreaLightComponentConfig.h>

#include <CoreLights/LightDelegateInterface.h>

namespace AZ
{
    namespace Render
    {
        class AreaLightComponentController final
            : private AreaLightRequestBus::Handler
        {
        public:
            friend class EditorAreaLightComponent;

            AZ_TYPE_INFO(AZ::Render::AreaLightComponentController, "{C185C0F7-0923-4EF7-94F7-B41D60FE535B}");
            static void Reflect(AZ::ReflectContext* context);
            COMMONFEATURESATOM_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
            COMMONFEATURESATOM_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
            COMMONFEATURESATOM_API static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);

            AreaLightComponentController() = default;
            COMMONFEATURESATOM_API AreaLightComponentController(const AreaLightComponentConfig& config);

            COMMONFEATURESATOM_API void Activate(EntityId entityId);
            COMMONFEATURESATOM_API void Deactivate();
            COMMONFEATURESATOM_API void SetConfiguration(const AreaLightComponentConfig& config);
            COMMONFEATURESATOM_API const AreaLightComponentConfig& GetConfiguration() const;

            //! Used by the editor to control visibility - the controller must remain active while invisible to handle light unit conversions.
            COMMONFEATURESATOM_API void SetVisibiliy(bool isVisible);

        private:

            AZ_DISABLE_COPY(AreaLightComponentController);

            // AreaLightRequestBus::Handler overrides ...
            COMMONFEATURESATOM_API const Color& GetColor() const override;
            COMMONFEATURESATOM_API void SetColor(const Color& color) override;
            COMMONFEATURESATOM_API bool GetLightEmitsBothDirections() const override;
            COMMONFEATURESATOM_API void SetLightEmitsBothDirections(bool value) override;
            COMMONFEATURESATOM_API bool GetUseFastApproximation() const override;
            COMMONFEATURESATOM_API void SetUseFastApproximation(bool useFastApproximation) override;
            COMMONFEATURESATOM_API PhotometricUnit GetIntensityMode() const override;
            COMMONFEATURESATOM_API float GetIntensity() const override;
            COMMONFEATURESATOM_API void SetIntensityAndMode(float intensity, PhotometricUnit intensityMode) override;
            COMMONFEATURESATOM_API void SetIntensity(float intensity, PhotometricUnit intensityMode) override;
            COMMONFEATURESATOM_API void SetIntensity(float intensity) override;
            COMMONFEATURESATOM_API float GetAttenuationRadius() const override;
            COMMONFEATURESATOM_API void SetAttenuationRadius(float radius) override;
            COMMONFEATURESATOM_API void SetAttenuationRadiusMode(LightAttenuationRadiusMode attenuationRadiusMode) override;
            COMMONFEATURESATOM_API void ConvertToIntensityMode(PhotometricUnit intensityMode) override;
            COMMONFEATURESATOM_API float GetSurfaceArea() const override;

            COMMONFEATURESATOM_API bool GetEnableShutters() const override;
            COMMONFEATURESATOM_API void SetEnableShutters(bool enabled) override;
            COMMONFEATURESATOM_API float GetInnerShutterAngle() const override;
            COMMONFEATURESATOM_API void SetInnerShutterAngle(float degrees) override;
            COMMONFEATURESATOM_API float GetOuterShutterAngle() const override;
            COMMONFEATURESATOM_API void SetOuterShutterAngle(float degrees) override;

            COMMONFEATURESATOM_API bool GetEnableShadow() const override;
            COMMONFEATURESATOM_API void SetEnableShadow(bool enabled) override;
            COMMONFEATURESATOM_API float GetShadowBias() const override;
            COMMONFEATURESATOM_API void SetShadowBias(float bias) override;
            COMMONFEATURESATOM_API ShadowmapSize GetShadowmapMaxSize() const override;
            COMMONFEATURESATOM_API void SetShadowmapMaxSize(ShadowmapSize size) override;
            COMMONFEATURESATOM_API ShadowFilterMethod GetShadowFilterMethod() const override;
            COMMONFEATURESATOM_API void SetShadowFilterMethod(ShadowFilterMethod method) override;
            COMMONFEATURESATOM_API uint32_t GetFilteringSampleCount() const override;
            COMMONFEATURESATOM_API void SetFilteringSampleCount(uint32_t count) override;
            COMMONFEATURESATOM_API float GetEsmExponent() const override;
            COMMONFEATURESATOM_API void SetEsmExponent(float exponent) override;
            COMMONFEATURESATOM_API float GetNormalShadowBias() const override;
            COMMONFEATURESATOM_API void SetNormalShadowBias(float bias) override;
            COMMONFEATURESATOM_API AreaLightComponentConfig::ShadowCachingMode GetShadowCachingMode() const override;
            COMMONFEATURESATOM_API void SetShadowCachingMode(AreaLightComponentConfig::ShadowCachingMode cachingMode) override;

            COMMONFEATURESATOM_API bool GetAffectsGI() const override;
            COMMONFEATURESATOM_API void SetAffectsGI(bool affectsGI) const override;
            COMMONFEATURESATOM_API float GetAffectsGIFactor() const override;
            COMMONFEATURESATOM_API void SetAffectsGIFactor(float affectsGIFactor) const override;

            COMMONFEATURESATOM_API uint32_t GetLightingChannelMask() const;
            COMMONFEATURESATOM_API void SetLightingChannelMask(uint32_t lightingChannelMask) override;

            COMMONFEATURESATOM_API AZ::Aabb GetLocalVisualizationBounds() const override;

            COMMONFEATURESATOM_API void HandleDisplayEntityViewport(
                const AzFramework::ViewportInfo& viewportInfo,
                AzFramework::DebugDisplayRequests& debugDisplay,
                bool isSelected);

            void VerifyLightTypeAndShapeComponent();

            void ConfigurationChanged();
            void IntensityChanged();
            void ChromaChanged();
            void AttenuationRadiusChanged();
            void ShuttersChanged();
            void ShadowsChanged();
            void LightingChannelMaskChanged();
            
            //! Handles calculating the attenuation radius when LightAttenuationRadiusMode is auto
            void AutoCalculateAttenuationRadius();
            //! Handles creating the light shape delegate. Separate function to allow for early returns once the correct shape interface is found.
            void CreateLightShapeDelegate();

            AZStd::unique_ptr<LightDelegateInterface> m_lightShapeDelegate;
            AreaLightComponentConfig m_configuration;
            EntityId m_entityId;
            bool m_isVisible = true;
        };

    } // namespace Render
} // AZ namespace
