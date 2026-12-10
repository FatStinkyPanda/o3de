/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AtomLyIntegration/CommonFeatures/CommonFeaturesAtomAPI.h>

#include <Atom/Feature/GradientGlobalIllumination/GradientGlobalIlluminationFeatureProcessorInterface.h>
#include <AtomLyIntegration/CommonFeatures/GradientGlobalIllumination/GradientGlobalIlluminationComponentBus.h>
#include <AtomLyIntegration/CommonFeatures/GradientGlobalIllumination/GradientGlobalIlluminationComponentConfig.h>
#include <AzCore/Asset/AssetCommon.h>
#include <AzCore/Component/Component.h>
#include <AzCore/Component/TickBus.h>

namespace UnitTest
{
    class GradientGlobalIlluminationComponentControllerFixture;
}

namespace AZ::Render
{
    class GradientGlobalIlluminationComponentController final
        : GradientGlobalIlluminationComponentRequestBus::Handler
        , Data::AssetBus::MultiHandler
        , AZ::TickBus::Handler
    {
    public:
        friend class EditorGradientGlobalIlluminationComponent;
        friend class UnitTest::GradientGlobalIlluminationComponentControllerFixture;

        AZ_CLASS_ALLOCATOR(GradientGlobalIlluminationComponentController, SystemAllocator);
        AZ_RTTI(AZ::Render::GradientGlobalIlluminationComponentController, "{D4E5F6A7-B8C9-0123-DEF0-123456789ABC}");

        static void Reflect(ReflectContext* context);
        COMMONFEATURESATOM_API static void GetProvidedServices(ComponentDescriptor::DependencyArrayType& provided);
        COMMONFEATURESATOM_API static void GetIncompatibleServices(ComponentDescriptor::DependencyArrayType& incompatible);

        GradientGlobalIlluminationComponentController() = default;
        COMMONFEATURESATOM_API GradientGlobalIlluminationComponentController(const GradientGlobalIlluminationComponentConfig& config);

        COMMONFEATURESATOM_API void Activate(EntityId entityId);
        COMMONFEATURESATOM_API void Deactivate();
        COMMONFEATURESATOM_API void SetConfiguration(const GradientGlobalIlluminationComponentConfig& config);
        COMMONFEATURESATOM_API const GradientGlobalIlluminationComponentConfig& GetConfiguration() const;

    private:
        AZ_DISABLE_COPY(GradientGlobalIlluminationComponentController);

        COMMONFEATURESATOM_API void SetLowColor(const Color& color) override;
        COMMONFEATURESATOM_API Color GetLowColor() const override;
        COMMONFEATURESATOM_API void SetMidColor(const Color& color) override;
        COMMONFEATURESATOM_API Color GetMidColor() const override;
        COMMONFEATURESATOM_API void SetHighColor(const Color& color) override;
        COMMONFEATURESATOM_API Color GetHighColor() const override;
        COMMONFEATURESATOM_API void SetGradientColors(const Color& low, const Color& mid, const Color& high) override;
        COMMONFEATURESATOM_API void SetExposure(float exposure) override;
        COMMONFEATURESATOM_API float GetExposure() const override;
        COMMONFEATURESATOM_API void SetFaceResolution(float resolution) override;
        COMMONFEATURESATOM_API float GetFaceResolution() const override;
        COMMONFEATURESATOM_API void SetUpdateMode(GradientGlobalIlluminationUpdateMode mode) override;
        COMMONFEATURESATOM_API GradientGlobalIlluminationUpdateMode GetUpdateMode() const override;

        COMMONFEATURESATOM_API void SetDetailTexture(const Data::Asset<RPI::StreamingImageAsset>& texture) override;
        COMMONFEATURESATOM_API Data::Asset<RPI::StreamingImageAsset> GetDetailTexture() const override;
        COMMONFEATURESATOM_API void SetDetailTextureAssetId(const Data::AssetId& id) override;
        COMMONFEATURESATOM_API Data::AssetId GetDetailTextureAssetId() const override;
        COMMONFEATURESATOM_API void SetDetailTextureAssetPath(const AZStd::string& path) override;
        COMMONFEATURESATOM_API AZStd::string GetDetailTextureAssetPath() const override;
        COMMONFEATURESATOM_API void SetDetailMapping(GradientGlobalIlluminationTextureMapping mapping) override;
        COMMONFEATURESATOM_API GradientGlobalIlluminationTextureMapping GetDetailMapping() const override;
        COMMONFEATURESATOM_API void SetDetailBlend(GradientGlobalIlluminationBlendMode blend) override;
        COMMONFEATURESATOM_API GradientGlobalIlluminationBlendMode GetDetailBlend() const override;
        COMMONFEATURESATOM_API void SetDetailStrength(float strength) override;
        COMMONFEATURESATOM_API float GetDetailStrength() const override;

        COMMONFEATURESATOM_API void SetSpecularTexture(const Data::Asset<RPI::StreamingImageAsset>& texture) override;
        COMMONFEATURESATOM_API Data::Asset<RPI::StreamingImageAsset> GetSpecularTexture() const override;
        COMMONFEATURESATOM_API void SetSpecularTextureAssetId(const Data::AssetId& id) override;
        COMMONFEATURESATOM_API Data::AssetId GetSpecularTextureAssetId() const override;
        COMMONFEATURESATOM_API void SetSpecularTextureAssetPath(const AZStd::string& path) override;
        COMMONFEATURESATOM_API AZStd::string GetSpecularTextureAssetPath() const override;
        COMMONFEATURESATOM_API void SetSpecularMapping(GradientGlobalIlluminationTextureMapping mapping) override;
        COMMONFEATURESATOM_API GradientGlobalIlluminationTextureMapping GetSpecularMapping() const override;
        COMMONFEATURESATOM_API void SetSpecularBlend(GradientGlobalIlluminationBlendMode blend) override;
        COMMONFEATURESATOM_API GradientGlobalIlluminationBlendMode GetSpecularBlend() const override;
        COMMONFEATURESATOM_API void SetSpecularStrength(float strength) override;
        COMMONFEATURESATOM_API float GetSpecularStrength() const override;

        COMMONFEATURESATOM_API void OnAssetReady(Data::Asset<Data::AssetData> asset) override;
        COMMONFEATURESATOM_API void OnAssetReloaded(Data::Asset<Data::AssetData> asset) override;
        COMMONFEATURESATOM_API void OnAssetError(Data::Asset<Data::AssetData> asset) override;

        COMMONFEATURESATOM_API void OnTick(float deltaTime, AZ::ScriptTimePoint time) override;

        void UpdateColors();
        bool IsActiveOwner() const;
        void ApplyConfiguration();
        COMMONFEATURESATOM_API void OnOwnerChanged(EntityId owner);

        //! Store the power-of-two CPU size, including when the requested GPU mode falls back.
        COMMONFEATURESATOM_API void SnapResolutionForCurrentMode();

        //! Subscribe and request asynchronous texture loading.
        void LoadDetailTexture();
        void LoadSpecularTexture();

        void PushDetailToFeatureProcessor();
        void PushSpecularToFeatureProcessor();

        void PushDetailParams();
        void PushSpecularParams();

    private:
        EntityId m_entityId;
        GradientGlobalIlluminationComponentConfig m_configuration;
        GradientGlobalIlluminationFeatureProcessorInterface* m_featureProcessor = nullptr;

        GradientGlobalIlluminationFeatureProcessorInterface::OwnerChangedEvent::Handler m_ownerChangedHandler
        {
            [this](EntityId owner)
            {
                OnOwnerChanged(owner);
            }
        };

        bool m_detailTextureNeedsUpdate = false;
        bool m_specularTextureNeedsUpdate = false;
    };
} // namespace AZ::Render
