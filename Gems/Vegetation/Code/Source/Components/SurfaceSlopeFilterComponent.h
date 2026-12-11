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
#include <Vegetation/Ebuses/FilterRequestBus.h>
#include <Vegetation/Ebuses/SurfaceSlopeFilterRequestBus.h>

namespace LmbrCentral
{
    template<typename, typename>
    class EditorWrappedComponentBase;
}

namespace Vegetation
{
    class SurfaceSlopeFilterConfig
        : public AZ::ComponentConfig
    {
    public:
        AZ_CLASS_ALLOCATOR(SurfaceSlopeFilterConfig, AZ::SystemAllocator);
        AZ_RTTI(SurfaceSlopeFilterConfig, "{6CEBAF3A-2A5C-4508-A351-9613E32CF63F}", AZ::ComponentConfig);
        static void Reflect(AZ::ReflectContext* context);
        FilterStage m_filterStage = FilterStage::Default;
        bool m_allowOverrides = false;
        float m_slopeMin = 0.0f;
        float m_slopeMax = 180.0f;
    };

    inline constexpr AZ::TypeId SurfaceSlopeFilterComponentTypeId{ "{2938AA64-9B84-4B18-A90F-25798A255B8C}" };

    /**
    * Component implementing VegetationFilterRequestBus that accepts/rejects based on slope
    */      
    class SurfaceSlopeFilterComponent
        : public AZ::Component
        , public FilterRequestBus::Handler
        , private SurfaceSlopeFilterRequestBus::Handler
    {
    public:
        template<typename, typename> friend class LmbrCentral::EditorWrappedComponentBase;
        AZ_COMPONENT(SurfaceSlopeFilterComponent, SurfaceSlopeFilterComponentTypeId);
        VEGETATION_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        VEGETATION_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        VEGETATION_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        VEGETATION_API static void Reflect(AZ::ReflectContext* context);

        VEGETATION_API SurfaceSlopeFilterComponent(const SurfaceSlopeFilterConfig& configuration);
        SurfaceSlopeFilterComponent() = default;
        ~SurfaceSlopeFilterComponent() = default;

        //////////////////////////////////////////////////////////////////////////
        // AZ::Component interface implementation
        VEGETATION_API void Activate() override;
        VEGETATION_API void Deactivate() override;
        VEGETATION_API bool ReadInConfig(const AZ::ComponentConfig* baseConfig) override;
        VEGETATION_API bool WriteOutConfig(AZ::ComponentConfig* outBaseConfig) const override;

        //////////////////////////////////////////////////////////////////////////
        // VegetationFilterRequestBus
        VEGETATION_API bool Evaluate(const InstanceData& instanceData) const override;
        VEGETATION_API FilterStage GetFilterStage() const override;
        VEGETATION_API void SetFilterStage(FilterStage filterStage) override;

    protected:
        //////////////////////////////////////////////////////////////////////////
        // SurfaceSlopeFilterRequestBus
        VEGETATION_API bool GetAllowOverrides() const override;
        VEGETATION_API void SetAllowOverrides(bool value) override;
        VEGETATION_API float GetSlopeMin() const override;
        VEGETATION_API void SetSlopeMin(float slopeMin) override;
        VEGETATION_API float GetSlopeMax() const override;
        VEGETATION_API void SetSlopeMax(float slopeMax) override;

    private:
        SurfaceSlopeFilterConfig m_configuration;
    };
}
