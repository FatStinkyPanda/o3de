/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AtomLyIntegration/CommonFeatures/CommonFeaturesAtomAPI.h>

#include <Atom/Feature/Mesh/MeshFeatureProcessorInterface.h>
#include <Atom/RPI.Public/Model/Model.h>
#include <Atom/Feature/LightingChannel/LightingChannelConfiguration.h>
#include <AtomLyIntegration/AtomImGuiTools/AtomImGuiToolsBus.h>
#include <AtomLyIntegration/CommonFeatures/Material/MaterialAssignment.h>
#include <AtomLyIntegration/CommonFeatures/Material/MaterialComponentBus.h>
#include <AtomLyIntegration/CommonFeatures/Mesh/MeshComponentBus.h>
#include <AtomLyIntegration/CommonFeatures/Mesh/MeshHandleStateBus.h>
#include <AzCore/Component/Component.h>
#include <AzCore/Component/ComponentBus.h>
#include <AzCore/Component/NonUniformScaleBus.h>
#include <AzCore/Component/TransformBus.h>
#include <AzCore/Instance/InstanceDatabase.h>
#include <AzFramework/Render/GeometryIntersectionBus.h>
#include <AzFramework/Visibility/BoundsBus.h>
#include <AzFramework/Visibility/VisibleGeometryBus.h>

namespace AZ
{
    namespace Render
    {
        //! A configuration structure for the MeshComponentController
        class MeshComponentConfig final
            : public AZ::ComponentConfig
        {
        public:
            AZ_RTTI(AZ::Render::MeshComponentConfig, "{63737345-51B1-472B-9355-98F99993909B}", ComponentConfig);
            AZ_CLASS_ALLOCATOR(MeshComponentConfig, SystemAllocator);
            static void Reflect(AZ::ReflectContext* context);

            // Editor helper functions
            bool IsAssetSet();
            COMMONFEATURESATOM_API bool LodTypeIsScreenCoverage();
            COMMONFEATURESATOM_API bool LodTypeIsSpecificLOD();
            COMMONFEATURESATOM_API bool ShowLodConfig();
            COMMONFEATURESATOM_API AZStd::vector<AZStd::pair<RPI::Cullable::LodOverride, AZStd::string>> GetLodOverrideValues();

            Data::Asset<RPI::ModelAsset> m_modelAsset = { AZ::Data::AssetLoadBehavior::QueueLoad };
            RHI::DrawItemSortKey m_sortKey = 0;
            bool m_excludeFromReflectionCubeMaps = false;
            bool m_isAlwaysDynamic = false;
            bool m_useForwardPassIblSpecular = false;
            bool m_isRayTracingEnabled = true;
            // the ModelAsset should support ray intersection if any one of the two flags are enabled.
            bool m_editorRayIntersection = false;       // Set to true if the config is for EditorMeshComponent so the ModelAsset always support ray intersection 
            bool m_enableRayIntersection = false;       // Set to true if a mesh need ray intersection support at runtime. 
            RPI::Cullable::LodType m_lodType = RPI::Cullable::LodType::Default;
            RPI::Cullable::LodOverride m_lodOverride = aznumeric_cast<RPI::Cullable::LodOverride>(0);
            float m_minimumScreenCoverage = 1.0f / 1080.0f;
            float m_qualityDecayRate = 0.5f;

            AZ::Render::LightingChannelConfiguration m_lightingChannelConfig;
        };

        class MeshComponentController final
            : private MeshComponentRequestBus::Handler
            , private MeshHandleStateRequestBus::Handler
            , private AtomImGuiTools::AtomImGuiMeshCallbackBus::Handler
            , public AzFramework::BoundsRequestBus::Handler
            , public AzFramework::VisibleGeometryRequestBus::Handler
            , public AzFramework::RenderGeometry::IntersectionRequestBus::Handler
            , private TransformNotificationBus::Handler
            , private MaterialConsumerRequestBus::Handler
            , private MaterialComponentNotificationBus::Handler
        {
        public:
            friend class EditorMeshComponent;

            AZ_CLASS_ALLOCATOR(MeshComponentController, AZ::SystemAllocator);
            AZ_RTTI(AZ::Render::MeshComponentController, "{D0F35FAC-4194-4C89-9487-D000DDB8B272}");

            COMMONFEATURESATOM_API ~MeshComponentController();

            static void Reflect(AZ::ReflectContext* context);
            COMMONFEATURESATOM_API static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);
            COMMONFEATURESATOM_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
            COMMONFEATURESATOM_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);

            MeshComponentController() = default;
            COMMONFEATURESATOM_API MeshComponentController(const MeshComponentConfig& config);

            COMMONFEATURESATOM_API void Activate(const AZ::EntityComponentIdPair& entityComponentIdPair);
            COMMONFEATURESATOM_API void Deactivate();
            COMMONFEATURESATOM_API void SetConfiguration(const MeshComponentConfig& config);
            COMMONFEATURESATOM_API const MeshComponentConfig& GetConfiguration() const;

        private:
            AZ_DISABLE_COPY(MeshComponentController);

            // MeshComponentRequestBus overrides ...
            COMMONFEATURESATOM_API void SetModelAsset(Data::Asset<RPI::ModelAsset> modelAsset) override;
            COMMONFEATURESATOM_API Data::Asset<const RPI::ModelAsset> GetModelAsset() const override;
            COMMONFEATURESATOM_API void SetModelAssetId(Data::AssetId modelAssetId) override;
            COMMONFEATURESATOM_API Data::AssetId GetModelAssetId() const override;
            COMMONFEATURESATOM_API void SetModelAssetPath(const AZStd::string& modelAssetPath) override;
            COMMONFEATURESATOM_API AZStd::string GetModelAssetPath() const override;
            COMMONFEATURESATOM_API AZ::Data::Instance<RPI::Model> GetModel() const override;

            // AtomImGuiTools::AtomImGuiMeshCallbackBus::Handler overrides ...
            COMMONFEATURESATOM_API const RPI::MeshDrawPacketLods* GetDrawPackets() const override;

            // MeshHandleStateRequestBus overrides ...
            COMMONFEATURESATOM_API const MeshFeatureProcessorInterface::MeshHandle* GetMeshHandle() const override;

            COMMONFEATURESATOM_API void SetSortKey(RHI::DrawItemSortKey sortKey) override;
            COMMONFEATURESATOM_API RHI::DrawItemSortKey GetSortKey() const override;

            COMMONFEATURESATOM_API void SetIsAlwaysDynamic(bool isAlwaysDynamic) override;
            COMMONFEATURESATOM_API bool GetIsAlwaysDynamic() const override;

            COMMONFEATURESATOM_API void SetLodType(RPI::Cullable::LodType lodType) override;
            COMMONFEATURESATOM_API RPI::Cullable::LodType GetLodType() const override;

            COMMONFEATURESATOM_API void SetLodOverride(RPI::Cullable::LodOverride lodOverride) override;
            COMMONFEATURESATOM_API RPI::Cullable::LodOverride GetLodOverride() const override;

            COMMONFEATURESATOM_API void SetMinimumScreenCoverage(float minimumScreenCoverage) override;
            COMMONFEATURESATOM_API float GetMinimumScreenCoverage() const override;

            COMMONFEATURESATOM_API void SetQualityDecayRate(float qualityDecayRate) override;
            COMMONFEATURESATOM_API float GetQualityDecayRate() const override;

            COMMONFEATURESATOM_API void SetVisibility(bool visible) override;
            COMMONFEATURESATOM_API bool GetVisibility() const override;

            COMMONFEATURESATOM_API void SetRayTracingEnabled(bool enabled) override;
            COMMONFEATURESATOM_API bool GetRayTracingEnabled() const override;

            COMMONFEATURESATOM_API void SetExcludeFromReflectionCubeMaps(bool excludeFromReflectionCubeMaps) override;
            COMMONFEATURESATOM_API bool GetExcludeFromReflectionCubeMaps() const override;

            // AzFramework::BoundsRequestBus::Handler overrides ...
            COMMONFEATURESATOM_API AZ::Aabb GetWorldBounds() const override;
            COMMONFEATURESATOM_API AZ::Aabb GetLocalBounds() const override;

            // AzFramework::VisibleGeometryRequestBus::Handler overrides ...
            COMMONFEATURESATOM_API void BuildVisibleGeometry(const AZ::Aabb& bounds, AzFramework::VisibleGeometryContainer& geometryContainer) const override;

            // Searches all shader items referenced by the material for one with a matching draw list tag.
            // Returns true if a matching tag was found. Otherwise, false.
            bool DoesMaterialUseDrawListTag(
                const AZ::Data::Instance<AZ::RPI::Material> material, const AZ::RHI::DrawListTag searchDrawListTag) const;

            // IntersectionRequestBus overrides ...
            COMMONFEATURESATOM_API AzFramework::RenderGeometry::RayResult RenderGeometryIntersect(const AzFramework::RenderGeometry::RayRequest& ray) const override;

            // TransformNotificationBus::Handler overrides ...
            COMMONFEATURESATOM_API void OnTransformChanged(const AZ::Transform& local, const AZ::Transform& world) override;

            // MaterialConsumerRequestBus::Handler overrides ...
            COMMONFEATURESATOM_API MaterialAssignmentId FindMaterialAssignmentId(
                const MaterialAssignmentLodIndex lod, const AZStd::string& label) const override;
            COMMONFEATURESATOM_API MaterialAssignmentLabelMap GetMaterialLabels() const override;
            COMMONFEATURESATOM_API MaterialAssignmentMap GetDefaultMaterialMap() const override;
            COMMONFEATURESATOM_API AZStd::unordered_set<AZ::Name> GetModelUvNames() const override;

            // MaterialComponentNotificationBus::Handler overrides ...
            COMMONFEATURESATOM_API void OnMaterialsUpdated(const MaterialAssignmentMap& materials) override;
            COMMONFEATURESATOM_API void OnMaterialPropertiesUpdated(const MaterialAssignmentMap& materials) override;

            //! Check if the model asset requires to be cloned (e.g. cloth) for unique model instances.
            //! @param modelAsset The model asset to check.
            //! @result True in case the model asset needs to be cloned before creating the model. False if there is a 1:1 relationship between
            //! the model asset and the model and it is static and shared. In the second case the m_originalModelAsset of the mesh handle is
            //! equal to the model asset that the model is linked to.
            static bool RequiresCloning(const Data::Asset<RPI::ModelAsset>& modelAsset);

            COMMONFEATURESATOM_API void HandleModelChange(const Data::Instance<RPI::Model>& model);
            COMMONFEATURESATOM_API void HandleObjectSrgCreate(const Data::Instance<RPI::ShaderResourceGroup>& objectSrg);
            void RegisterModel();
            void UnregisterModel();
            void RefreshModelRegistration();

            RPI::Cullable::LodConfiguration GetMeshLodConfiguration() const;

            COMMONFEATURESATOM_API void HandleNonUniformScaleChange(const AZ::Vector3& nonUniformScale);

            void LightingChannelMaskChanged();

            Render::MeshFeatureProcessorInterface* m_meshFeatureProcessor = nullptr;
            Render::MeshFeatureProcessorInterface::MeshHandle m_meshHandle;
            TransformInterface* m_transformInterface = nullptr;
            AZ::EntityComponentIdPair m_entityComponentIdPair;
            bool m_isVisible = true;
            MeshComponentConfig m_configuration;
            AZ::Vector3 m_cachedNonUniformScale = AZ::Vector3::CreateOne();
            //! Cached bus to use to notify RenderGeometry::Intersector the entity/component has changed.
            AzFramework::RenderGeometry::IntersectionNotificationBus::BusPtr m_intersectionNotificationBus;

            MeshHandleDescriptor::ModelChangedEvent::Handler m_modelChangedEventHandler
            {
                [&](const Data::Instance<RPI::Model>& model) { HandleModelChange(model); }
            };
            
            MeshHandleDescriptor::ObjectSrgCreatedEvent::Handler m_objectSrgCreatedHandler
            {
                [&](const Data::Instance<RPI::ShaderResourceGroup>& objectSrg) { HandleObjectSrgCreate(objectSrg); }
            };

            AZ::NonUniformScaleChangedEvent::Handler m_nonUniformScaleChangedHandler
            {
                [&](const AZ::Vector3& nonUniformScale) { HandleNonUniformScaleChange(nonUniformScale); }
            };
        };
    } // namespace Render
} // namespace AZ
