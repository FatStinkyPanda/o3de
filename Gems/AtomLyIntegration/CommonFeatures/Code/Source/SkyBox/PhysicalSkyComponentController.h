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
#include <AtomLyIntegration/CommonFeatures/SkyBox/PhysicalSkyComponentConfig.h>
#include <AtomLyIntegration/CommonFeatures/SkyBox/PhysicalSkyBus.h>
#include <Atom/Feature/SkyBox/SkyBoxFogBus.h>
#include <Atom/Feature/SkyBox/SkyBoxFeatureProcessorInterface.h>

namespace AZ
{
    namespace Render
    {
        class PhysicalSkyComponentController final
            : public TransformNotificationBus::Handler
            , public PhysicalSkyRequestBus::Handler
            , public SkyBoxFogRequestBus::Handler
        {
        public:
            friend class EditorPhysicalSkyComponent;

            AZ_TYPE_INFO(AZ::Render::PhysicalSkyComponentController, "{C3EEB94D-AEB9-4727-9493-791F86924804}");
            static void Reflect(AZ::ReflectContext* context);
            COMMONFEATURESATOM_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
            COMMONFEATURESATOM_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
            COMMONFEATURESATOM_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);

            PhysicalSkyComponentController() = default;
            COMMONFEATURESATOM_API PhysicalSkyComponentController(const PhysicalSkyComponentConfig& config);

            COMMONFEATURESATOM_API void Activate(EntityId entityId);
            COMMONFEATURESATOM_API void Deactivate();
            COMMONFEATURESATOM_API void SetConfiguration(const PhysicalSkyComponentConfig& config);
            COMMONFEATURESATOM_API const PhysicalSkyComponentConfig& GetConfiguration() const;

        private:
            AZ_DISABLE_COPY(PhysicalSkyComponentController);

            // TransformNotificationBus::Handler overrides ...
            COMMONFEATURESATOM_API void OnTransformChanged(const AZ::Transform& local, const AZ::Transform& world) override;

            // PhysicalSkyRequestBus::Handler overrides ...
            COMMONFEATURESATOM_API void SetTurbidity(int turbidity) override;
            COMMONFEATURESATOM_API int GetTurbidity() override;
            COMMONFEATURESATOM_API void SetSunRadiusFactor(float factor) override;
            COMMONFEATURESATOM_API float GetSunRadiusFactor() override;
            COMMONFEATURESATOM_API void SetSkyIntensity(float intensity, PhotometricUnit unit) override;
            COMMONFEATURESATOM_API void SetSkyIntensity(float intensity) override;
            COMMONFEATURESATOM_API float GetSkyIntensity(PhotometricUnit unit) override;
            COMMONFEATURESATOM_API float GetSkyIntensity() override;
            COMMONFEATURESATOM_API void SetSunIntensity(float intensity, PhotometricUnit unit) override;
            COMMONFEATURESATOM_API void SetSunIntensity(float intensity) override;
            COMMONFEATURESATOM_API float GetSunIntensity(PhotometricUnit unit) override;
            COMMONFEATURESATOM_API float GetSunIntensity() override;

            // SkyBoxFogRequestBus::Handler overrides ...
            COMMONFEATURESATOM_API void SetEnabled(bool enable) override;
            COMMONFEATURESATOM_API bool IsEnabled() const override;
            COMMONFEATURESATOM_API void SetColor(const AZ::Color& color) override;
            COMMONFEATURESATOM_API const AZ::Color& GetColor() const override;
            COMMONFEATURESATOM_API void SetTopHeight(float topHeight) override;
            COMMONFEATURESATOM_API float GetTopHeight() const override;
            COMMONFEATURESATOM_API void SetBottomHeight(float bottomHeight) override;
            COMMONFEATURESATOM_API float GetBottomHeight() const override;

            //! Get Sun azimuth and altitude from entity transform, without scale
            SunPosition GetSunTransform(const AZ::Transform& world);

            TransformInterface* m_transformInterface = nullptr;
            SkyBoxFeatureProcessorInterface* m_featureProcessorInterface = nullptr;
            PhysicalSkyComponentConfig m_configuration;
            EntityId m_entityId;
            bool m_isActive = false;

            // For light unit update on UI
            PhotometricValue m_skyPhotometricValue;
            PhotometricValue m_sunPhotometricValue;
        };
    }
}
