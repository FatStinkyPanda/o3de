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
#include <AzCore/Component/NonUniformScaleBus.h>
#include <AtomLyIntegration/CommonFeatures/Decals/DecalBus.h>
#include <AtomLyIntegration/CommonFeatures/Decals/DecalComponentConfig.h>
#include <Atom/Feature/Decals/DecalFeatureProcessorInterface.h>

namespace AZ
{
    namespace Render
    {
        class DecalComponentController final
            : private TransformNotificationBus::Handler
            , public DecalRequestBus::Handler
        {
        public:
            friend class EditorDecalComponent;

            AZ_TYPE_INFO(AZ::Render::DecalComponentController, "{95834373-5D39-4C96-B0B2-F06E6B40B5BB}");
            static void Reflect(AZ::ReflectContext* context);
            COMMONFEATURESATOM_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
            COMMONFEATURESATOM_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
            COMMONFEATURESATOM_API static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);

            DecalComponentController() = default;
            COMMONFEATURESATOM_API DecalComponentController(const DecalComponentConfig& config);

            COMMONFEATURESATOM_API void Activate(EntityId entityId);
            COMMONFEATURESATOM_API void Deactivate();
            COMMONFEATURESATOM_API void SetConfiguration(const DecalComponentConfig& config);
            COMMONFEATURESATOM_API const DecalComponentConfig& GetConfiguration() const;

        private:

            AZ_DISABLE_COPY(DecalComponentController);

            // TransformNotificationBus::Handler overrides ...
            COMMONFEATURESATOM_API void OnTransformChanged(const AZ::Transform& local, const AZ::Transform& world) override;

            // DecalRequestBus::Handler overrides ...
            COMMONFEATURESATOM_API float GetAttenuationAngle() const override;
            COMMONFEATURESATOM_API void SetAttenuationAngle(float intensity) override;
            COMMONFEATURESATOM_API const AZ::Vector3& GetDecalColor() const override;
            COMMONFEATURESATOM_API void SetDecalColor(const AZ::Vector3& color) override;
            COMMONFEATURESATOM_API float GetDecalColorFactor() const override;
            COMMONFEATURESATOM_API void SetDecalColorFactor(float colorFactor) override;
            COMMONFEATURESATOM_API float GetOpacity() const override;
            COMMONFEATURESATOM_API void SetOpacity(float opacity) override;
            COMMONFEATURESATOM_API float GetNormalMapOpacity() const override;
            COMMONFEATURESATOM_API void SetNormalMapOpacity(float opacity) override;
            COMMONFEATURESATOM_API float GetMaxDrawDistance() const override;
            COMMONFEATURESATOM_API void SetMaxDrawDistance(float maxDrawDistance) override;
            COMMONFEATURESATOM_API uint8_t GetSortKey() const override;
            COMMONFEATURESATOM_API void SetSortKey(uint8_t sortKeys) override;
            COMMONFEATURESATOM_API void SetMaterialAssetId(Data::AssetId) override;
            COMMONFEATURESATOM_API Data::AssetId GetMaterialAssetId() const override;

            COMMONFEATURESATOM_API void ConfigurationChanged();
            void AttenuationAngleChanged();
            void DecalColorChanged();
            void DecalColorFactorChanged();
            void OpacityChanged();
            void NormalMapOpacityChanged();
            void MaxDrawDistanceChanged();
            void SortKeyChanged();
            void MaterialChanged();
            COMMONFEATURESATOM_API void HandleNonUniformScaleChange(const AZ::Vector3& nonUniformScale);

            DecalComponentConfig m_configuration;
            DecalFeatureProcessorInterface* m_featureProcessor = nullptr;
            DecalFeatureProcessorInterface::DecalHandle m_handle;
            EntityId m_entityId;
            AZ::Vector3 m_cachedNonUniformScale = AZ::Vector3::CreateOne();

            AZ::NonUniformScaleChangedEvent::Handler m_nonUniformScaleChangedHandler
            {
                [&](const AZ::Vector3& nonUniformScale) { HandleNonUniformScaleChange(nonUniformScale); }
            };
        };
    } // namespace Render
} // AZ namespace
