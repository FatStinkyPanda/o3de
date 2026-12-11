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
#include <Vegetation/Ebuses/DescriptorSelectorRequestBus.h>
#include <Vegetation/Ebuses/DescriptorWeightSelectorRequestBus.h>
#include <GradientSignal/GradientSampler.h>
#include <LmbrCentral/Dependency/DependencyMonitor.h>

namespace LmbrCentral
{
    template<typename, typename>
    class EditorWrappedComponentBase;
}

namespace Vegetation
{
    class DescriptorWeightSelectorConfig
        : public AZ::ComponentConfig
    {
    public:
        AZ_CLASS_ALLOCATOR(DescriptorWeightSelectorConfig, AZ::SystemAllocator);
        AZ_RTTI(DescriptorWeightSelectorConfig, "{382116B1-5843-42A3-915B-A3BFC3CFAB78}", AZ::ComponentConfig);
        static void Reflect(AZ::ReflectContext* context);

        SortBehavior m_sortBehavior = SortBehavior::Unsorted;
        GradientSignal::GradientSampler m_gradientSampler;
    };

    inline constexpr AZ::TypeId DescriptorWeightSelectorComponentTypeId{ "{D282AF06-4D89-4353-B4E5-92E5389C8EF7}" };

    /**
    * Default placement logic for vegetation in an area
    */
    class DescriptorWeightSelectorComponent
        : public AZ::Component
        , private DescriptorSelectorRequestBus::Handler
        , private DescriptorWeightSelectorRequestBus::Handler
    {
    public:
        template<typename, typename> friend class LmbrCentral::EditorWrappedComponentBase;
        AZ_COMPONENT(DescriptorWeightSelectorComponent, DescriptorWeightSelectorComponentTypeId);
        VEGETATION_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        VEGETATION_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        VEGETATION_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        VEGETATION_API static void Reflect(AZ::ReflectContext* context);

        VEGETATION_API DescriptorWeightSelectorComponent(const DescriptorWeightSelectorConfig& configuration);
        DescriptorWeightSelectorComponent() = default;
        ~DescriptorWeightSelectorComponent() = default;

        //////////////////////////////////////////////////////////////////////////
        // AZ::Component interface implementation
        VEGETATION_API void Activate() override;
        VEGETATION_API void Deactivate() override;
        VEGETATION_API bool ReadInConfig(const AZ::ComponentConfig* baseConfig) override;
        VEGETATION_API bool WriteOutConfig(AZ::ComponentConfig* outBaseConfig) const override;

        //////////////////////////////////////////////////////////////////////////
        // DescriptorSelectorRequestBus
        VEGETATION_API void SelectDescriptors(const DescriptorSelectorParams& params, DescriptorPtrVec& descriptors) const override;

    protected:
        //////////////////////////////////////////////////////////////////////////
        // DescriptorWeightSelectorRequestBus
        VEGETATION_API SortBehavior GetSortBehavior() const override;
        VEGETATION_API void SetSortBehavior(SortBehavior behavior) override;
        VEGETATION_API GradientSignal::GradientSampler& GetGradientSampler() override;

    private:
        DescriptorWeightSelectorConfig m_configuration;
        LmbrCentral::DependencyMonitor m_dependencyMonitor;
    };
}
