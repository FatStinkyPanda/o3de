/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <Terrain/TerrainAPI.h>

#include <AzCore/Asset/AssetCommon.h>
#include <AzCore/Component/Component.h>
#include <AzCore/Component/TickBus.h>
#include <AzCore/Serialization/EditContext.h>

#include <Atom/RPI.Reflect/Material/MaterialAsset.h>

#include <LmbrCentral/Shape/ShapeComponentBus.h>

#include <SurfaceData/SurfaceDataTypes.h>
#include <TerrainRenderer/TerrainAreaMaterialRequestBus.h>

namespace LmbrCentral
{
    template<typename, typename>
    class EditorWrappedComponentBase;
}

namespace Terrain
{
    struct TerrainSurfaceMaterialMapping final
    {
        AZ_CLASS_ALLOCATOR(TerrainSurfaceMaterialMapping, AZ::SystemAllocator);
        AZ_RTTI(TerrainSurfaceMaterialMapping, "{37D2A586-CDDD-4FB7-A7D6-0B4CC575AB8C}");
        static void Reflect(AZ::ReflectContext* context);

        AZ::Data::Asset<AZ::RPI::MaterialAsset> m_materialAsset;
        AZ::Data::Instance<AZ::RPI::Material> m_materialInstance;

        // Surface tags not used by default material
        SurfaceData::SurfaceTag m_surfaceTag;
        SurfaceData::SurfaceTag m_previousTag;
    };

    class TerrainSurfaceMaterialsListConfig : public AZ::ComponentConfig
    {
    public:
        AZ_CLASS_ALLOCATOR(TerrainSurfaceMaterialsListConfig, AZ::SystemAllocator);
        AZ_RTTI(TerrainSurfaceMaterialsListConfig, "{68A1CB1B-C835-4C3A-8D1C-08692E07711A}", AZ::ComponentConfig);
        static void Reflect(AZ::ReflectContext* context);

        TERRAIN_API TerrainSurfaceMaterialsListConfig();

        TerrainSurfaceMaterialMapping m_defaultSurfaceMaterial;
        AZStd::vector<TerrainSurfaceMaterialMapping> m_surfaceMaterials;
    private:
        static const AZ::Edit::ElementData* GetDynamicData(const void* handlerPtr, const void* elementPtr, const AZ::Uuid& elementType);
        AZ::Edit::ElementData m_hideSurfaceTagData;
        static inline AZ::Edit::AttributeData<AZ::Crc32> m_hideAttribute{AZ::Edit::PropertyVisibility::Hide};
    };

    class TerrainSurfaceMaterialsListComponent
        : public AZ::Component
        , private TerrainAreaMaterialRequestBus::Handler
        , private AZ::Data::AssetBus::MultiHandler
        , private AZ::TickBus::Handler
        , private LmbrCentral::ShapeComponentNotificationsBus::Handler
    {
    public:
        template<typename, typename>
        friend class LmbrCentral::EditorWrappedComponentBase;
        AZ_COMPONENT(TerrainSurfaceMaterialsListComponent, "{93CF3938-FBC3-4E55-B825-27BA94A5CD35}");
        TERRAIN_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        TERRAIN_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        TERRAIN_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        TERRAIN_API static void Reflect(AZ::ReflectContext* context);

        TERRAIN_API TerrainSurfaceMaterialsListComponent(const TerrainSurfaceMaterialsListConfig& configuration);
        TerrainSurfaceMaterialsListComponent() = default;
        ~TerrainSurfaceMaterialsListComponent() = default;

        //////////////////////////////////////////////////////////////////////////
        // AZ::Component interface implementation
        TERRAIN_API void Activate() override;
        TERRAIN_API void Deactivate() override;
        TERRAIN_API bool ReadInConfig(const AZ::ComponentConfig* baseConfig) override;
        TERRAIN_API bool WriteOutConfig(AZ::ComponentConfig* outBaseConfig) const override;

    private:
        ////////////////////////////////////////////////////////////////////////
        // ShapeComponentNotificationsBus
        TERRAIN_API void OnShapeChanged(ShapeComponentNotifications::ShapeChangeReasons reasons) override;

        //////////////////////////////////////////////////////////////////////////
        // TerrainAreaMaterialRequestBus
        TERRAIN_API const AZ::Aabb& GetTerrainSurfaceMaterialRegion() const override;
        TERRAIN_API const AZStd::vector<TerrainSurfaceMaterialMapping>& GetSurfaceMaterialMappings() const override;
        TERRAIN_API const TerrainSurfaceMaterialMapping& GetDefaultMaterial() const override;

        //////////////////////////////////////////////////////////////////////////
        // AZ::TickBus::Handler
        TERRAIN_API void OnTick(float deltaTime, AZ::ScriptTimePoint time) override;

        //////////////////////////////////////////////////////////////////////////
        // AZ::Data::AssetBus::Handler
        TERRAIN_API void OnAssetReady(AZ::Data::Asset<AZ::Data::AssetData> asset) override;
        TERRAIN_API void OnAssetReloaded(AZ::Data::Asset<AZ::Data::AssetData> asset) override;

        void OnAssetReadyPostTick(AZ::Data::Asset<AZ::Data::AssetData> asset);
        void OnAssetReloadedPostTick(AZ::Data::Asset<AZ::Data::AssetData> asset);

        TerrainSurfaceMaterialsListConfig m_configuration;

        AZ::Aabb m_cachedAabb{ AZ::Aabb::CreateNull() };
    };
} // namespace Terrain
