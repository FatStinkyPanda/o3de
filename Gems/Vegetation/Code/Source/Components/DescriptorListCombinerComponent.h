/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <Vegetation/VegetationAPI.h>

#include <AzCore/Component/Component.h>
#include <LmbrCentral/Dependency/DependencyMonitor.h>
#include <SurfaceData/SurfaceDataTagEnumeratorRequestBus.h>
#include <SurfaceData/SurfaceDataTagEnumeratorRequestBus.h>
#include <Vegetation/Ebuses/DescriptorListCombinerRequestBus.h>
#include <Vegetation/Ebuses/DescriptorProviderRequestBus.h>

namespace LmbrCentral
{
    template<typename, typename>
    class EditorWrappedComponentBase;
}

namespace Vegetation
{
    class DescriptorListCombinerConfig
        : public AZ::ComponentConfig
    {
    public:
        AZ_CLASS_ALLOCATOR(DescriptorListCombinerConfig, AZ::SystemAllocator);
        AZ_RTTI(DescriptorListCombinerConfig, "{A62E9C87-093C-4534-AB48-DEF8EC80C190}", AZ::ComponentConfig);
        static void Reflect(AZ::ReflectContext* context);
        AZStd::vector<AZ::EntityId> m_descriptorProviders;

        size_t GetNumDescriptors() const;
        AZ::EntityId GetDescriptorEntityId(int index) const;
        void RemoveDescriptorEntityId(int index);
        void SetDescriptorEntityId(int index, AZ::EntityId entityId);
        void AddDescriptorEntityId(AZ::EntityId entityId);
    };

    inline constexpr AZ::TypeId DescriptorListCombinerComponentTypeId{ "{1A1267EA-8A29-42AE-A385-BB0E60899EEF}" };

    /**
    * Retrieve a list of descriptors from multiple providers
    */
    class DescriptorListCombinerComponent
        : public AZ::Component
        , private DescriptorProviderRequestBus::Handler
        , private DescriptorListCombinerRequestBus::Handler
        , private SurfaceData::SurfaceDataTagEnumeratorRequestBus::Handler
    {
    public:
        template<typename, typename> friend class LmbrCentral::EditorWrappedComponentBase;
        AZ_COMPONENT(DescriptorListCombinerComponent, DescriptorListCombinerComponentTypeId);
        VEGETATION_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        VEGETATION_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        VEGETATION_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        VEGETATION_API static void Reflect(AZ::ReflectContext* context);

        VEGETATION_API DescriptorListCombinerComponent(const DescriptorListCombinerConfig& configuration);
        DescriptorListCombinerComponent() = default;
        ~DescriptorListCombinerComponent() = default;

        //////////////////////////////////////////////////////////////////////////
        // AZ::Component interface implementation
        VEGETATION_API void Activate() override;
        VEGETATION_API void Deactivate() override;
        VEGETATION_API bool ReadInConfig(const AZ::ComponentConfig* baseConfig) override;
        VEGETATION_API bool WriteOutConfig(AZ::ComponentConfig* outBaseConfig) const override;

        //////////////////////////////////////////////////////////////////////////
        // DescriptorProviderRequestBus
        VEGETATION_API void GetDescriptors(DescriptorPtrVec& descriptors) const override;

        //////////////////////////////////////////////////////////////////////////
        // SurfaceData::SurfaceDataTagEnumeratorRequestBus
        VEGETATION_API void GetInclusionSurfaceTags(SurfaceData::SurfaceTagVector& tags, bool& includeAll) const override;
        VEGETATION_API void GetExclusionSurfaceTags(SurfaceData::SurfaceTagVector& tags) const override;

    protected:
        //////////////////////////////////////////////////////////////////////////
        // DescriptorListCombinerRequestBus
        VEGETATION_API size_t GetNumDescriptors() const override;
        VEGETATION_API AZ::EntityId GetDescriptorEntityId(int index) const override;
        VEGETATION_API void RemoveDescriptorEntityId(int index) override;
        VEGETATION_API void SetDescriptorEntityId(int index, AZ::EntityId entityId) override;
        VEGETATION_API void AddDescriptorEntityId(AZ::EntityId entityId) override;

    private:
        DescriptorListCombinerConfig m_configuration;
        LmbrCentral::DependencyMonitor m_dependencyMonitor;

        void SetupDependencies();
    };
}
