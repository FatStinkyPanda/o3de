/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <Terrain/TerrainAPI.h>

#include <AzCore/Component/Component.h>
#include <TerrainRenderer/TerrainFeatureProcessor.h>

namespace LmbrCentral
{
    template<typename, typename>
    class EditorWrappedComponentBase;
}

namespace AZ::RPI
{
    class Scene;
}

namespace Terrain
{
    struct TerrainWorldRendererConfig final
        : public AZ::ComponentConfig
    {
        AZ_CLASS_ALLOCATOR(TerrainWorldRendererConfig, AZ::SystemAllocator);
        AZ_RTTI(TerrainWorldRendererConfig, "{08C5863C-092D-4A69-8226-4978E4F6E343}", AZ::ComponentConfig);
        static void Reflect(AZ::ReflectContext* context);

        DetailMaterialConfiguration m_detailMaterialConfig;
        MeshConfiguration m_meshConfig;
        ClipmapConfiguration m_clipmapConfig;
    };


    class TerrainWorldRendererComponent
        : public AZ::Component
    {
    public:
        template<typename, typename>
        friend class LmbrCentral::EditorWrappedComponentBase;
        AZ_COMPONENT(TerrainWorldRendererComponent, "{3B0DB71E-5944-437C-8C88-70F8B405BFC7}");
        TERRAIN_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        TERRAIN_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        TERRAIN_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        TERRAIN_API static void Reflect(AZ::ReflectContext* context);

        TERRAIN_API TerrainWorldRendererComponent(const TerrainWorldRendererConfig& configuration);
        TerrainWorldRendererComponent() = default;
        TERRAIN_API ~TerrainWorldRendererComponent() override;

        //////////////////////////////////////////////////////////////////////////
        // AZ::Component interface implementation
        TERRAIN_API void Activate() override;
        TERRAIN_API void Deactivate() override;
        TERRAIN_API bool ReadInConfig(const AZ::ComponentConfig* baseConfig) override;
        TERRAIN_API bool WriteOutConfig(AZ::ComponentConfig* outBaseConfig) const override;

    protected:

        AZ::RPI::Scene* GetScene() const;

    private:
        TerrainWorldRendererConfig m_configuration;
        bool m_terrainRendererActive{ false };
        TerrainFeatureProcessor* m_terrainFeatureProcessor{ nullptr };
    };
}
