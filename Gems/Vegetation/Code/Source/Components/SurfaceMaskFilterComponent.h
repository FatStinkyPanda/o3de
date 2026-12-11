/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <Vegetation/VegetationAPI.h>

#include <LmbrCentral/Dependency/DependencyMonitor.h>
#include <AzCore/Component/Component.h>
#include <Vegetation/Ebuses/FilterRequestBus.h>
#include <Vegetation/Ebuses/SurfaceMaskFilterRequestBus.h>
#include <SurfaceData/SurfaceDataTypes.h>
#include <SurfaceData/SurfaceDataTagEnumeratorRequestBus.h>

namespace LmbrCentral
{
    template<typename, typename>
    class EditorWrappedComponentBase;
}

namespace Vegetation
{
    /**
    * Configuration of the vegetation surface acceptance filter
    */
    class SurfaceMaskFilterConfig
        : public AZ::ComponentConfig
    {
    public:
        AZ_CLASS_ALLOCATOR(SurfaceMaskFilterConfig, AZ::SystemAllocator);
        AZ_RTTI(SurfaceMaskFilterConfig, "{5B085DA7-CDC9-47C7-B2DB-BA5DD5AA2FB5}", AZ::ComponentConfig);
        VEGETATION_API SurfaceMaskFilterConfig();
        static void Reflect(AZ::ReflectContext* context);
        FilterStage m_filterStage = FilterStage::Default;
        bool m_allowOverrides = false;
        SurfaceData::SurfaceTagVector m_inclusiveSurfaceMasks;
        float m_inclusiveWeightMin = 0.1f;
        float m_inclusiveWeightMax = 1.0f;
        SurfaceData::SurfaceTagVector m_exclusiveSurfaceMasks;
        float m_exclusiveWeightMin = 0.1f;
        float m_exclusiveWeightMax = 1.0f;

        size_t GetNumInclusiveTags() const;
        AZ::Crc32 GetInclusiveTag(int tagIndex) const;
        void RemoveInclusiveTag(int tagIndex);
        void AddInclusiveTag(AZStd::string tag);

        size_t GetNumExclusiveTags() const;
        AZ::Crc32 GetExclusiveTag(int tagIndex) const;
        void RemoveExclusiveTag(int tagIndex);
        void AddExclusiveTag(AZStd::string tag);
    };

    inline constexpr AZ::TypeId SurfaceMaskFilterComponentTypeId{ "{62AAAD68-DF4F-4551-8F78-2C72CEF79ED6}" };

    /**
    * Accepts the placement of vegetation based on surface tags and/or depth between two surface tags
    */
    class SurfaceMaskFilterComponent
        : public AZ::Component
        , protected FilterRequestBus::Handler
        , private SurfaceMaskFilterRequestBus::Handler
        , private SurfaceData::SurfaceDataTagEnumeratorRequestBus::Handler
    {
    public:
        template<typename, typename> friend class LmbrCentral::EditorWrappedComponentBase;
        AZ_COMPONENT(SurfaceMaskFilterComponent, SurfaceMaskFilterComponentTypeId);
        VEGETATION_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        VEGETATION_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        VEGETATION_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        VEGETATION_API static void Reflect(AZ::ReflectContext* context);

        VEGETATION_API SurfaceMaskFilterComponent(const SurfaceMaskFilterConfig& configuration);
        SurfaceMaskFilterComponent() = default;
        ~SurfaceMaskFilterComponent() = default;

        //////////////////////////////////////////////////////////////////////////
        // AZ::Component interface implementation
        VEGETATION_API void Activate() override;
        VEGETATION_API void Deactivate() override;
        VEGETATION_API bool ReadInConfig(const AZ::ComponentConfig* baseConfig) override;
        VEGETATION_API bool WriteOutConfig(AZ::ComponentConfig* outBaseConfig) const override;

        //////////////////////////////////////////////////////////////////////////
        // SurfaceData::SurfaceDataTagEnumeratorRequestBus
        VEGETATION_API void GetInclusionSurfaceTags(SurfaceData::SurfaceTagVector& tags, bool& includeAll) const override;
        VEGETATION_API void GetExclusionSurfaceTags(SurfaceData::SurfaceTagVector& tags) const override;

        //////////////////////////////////////////////////////////////////////////
        // VegetationFilterRequestBus
        VEGETATION_API bool Evaluate(const InstanceData& instanceData) const override;
        VEGETATION_API FilterStage GetFilterStage() const override;
        VEGETATION_API void SetFilterStage(FilterStage filterStage) override;

    protected:
        //////////////////////////////////////////////////////////////////////////
        // SurfaceMaskFilterRequestBus
        VEGETATION_API bool GetAllowOverrides() const override;
        VEGETATION_API void SetAllowOverrides(bool value) override;
        VEGETATION_API size_t GetNumInclusiveTags() const override;
        VEGETATION_API AZ::Crc32 GetInclusiveTag(int tagIndex) const override;
        VEGETATION_API void RemoveInclusiveTag(int tagIndex) override;
        VEGETATION_API void AddInclusiveTag(AZStd::string tag) override;
        VEGETATION_API size_t GetNumExclusiveTags() const override;
        VEGETATION_API AZ::Crc32 GetExclusiveTag(int tagIndex) const override;
        VEGETATION_API void RemoveExclusiveTag(int tagIndex) override;
        VEGETATION_API void AddExclusiveTag(AZStd::string tag) override;
        VEGETATION_API float GetInclusiveWeightMin() const override;
        VEGETATION_API void SetInclusiveWeightMin(float value) override;
        VEGETATION_API float GetInclusiveWeightMax() const override;
        VEGETATION_API void SetInclusiveWeightMax(float value) override;
        VEGETATION_API float GetExclusiveWeightMin() const override;
        VEGETATION_API void SetExclusiveWeightMin(float value) override;
        VEGETATION_API float GetExclusiveWeightMax() const override;
        VEGETATION_API void SetExclusiveWeightMax(float value) override;

    private:
        SurfaceMaskFilterConfig m_configuration;
        LmbrCentral::DependencyMonitor m_dependencyMonitor;
    };
}
