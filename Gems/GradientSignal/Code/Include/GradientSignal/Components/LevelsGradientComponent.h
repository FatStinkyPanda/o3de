/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <GradientSignal/GradientSignalAPI.h>

#include <AzCore/Component/Component.h>
#include <AzCore/std/parallel/shared_mutex.h>
#include <GradientSignal/Ebuses/GradientRequestBus.h>
#include <GradientSignal/Ebuses/LevelsGradientRequestBus.h>
#include <GradientSignal/GradientSampler.h>
#include <LmbrCentral/Dependency/DependencyMonitor.h>

namespace LmbrCentral
{
    template<typename, typename>
    class EditorWrappedComponentBase;
}

namespace GradientSignal
{
    class LevelsGradientConfig
        : public AZ::ComponentConfig
    {
    public:
        AZ_CLASS_ALLOCATOR(LevelsGradientConfig, AZ::SystemAllocator);
        AZ_RTTI(LevelsGradientConfig, "{02F01CCC-CA6F-462F-BDEC-9A7EAC730D33}", AZ::ComponentConfig);
        static void Reflect(AZ::ReflectContext* context);
        GradientSampler m_gradientSampler;
        float m_inputMin = 0.0f;
        float m_inputMid = 1.0f;
        float m_inputMax = 1.0f;
        float m_outputMin = 0.0f;
        float m_outputMax = 1.0f;
    };

    inline constexpr AZ::TypeId LevelsGradientComponentTypeId{ "{F8EF5F6E-6D4A-441B-A5C2-DE1775918C24}" };

    /**
    * calculates a gradient value by converting values from another gradient to another's range
    */      
    class LevelsGradientComponent
        : public AZ::Component
        , private GradientRequestBus::Handler
        , private LevelsGradientRequestBus::Handler
    {
    public:
        template<typename, typename> friend class LmbrCentral::EditorWrappedComponentBase;
        AZ_COMPONENT(LevelsGradientComponent, LevelsGradientComponentTypeId);
        GRADIENTSIGNAL_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        GRADIENTSIGNAL_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        GRADIENTSIGNAL_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        GRADIENTSIGNAL_API static void Reflect(AZ::ReflectContext* context);

        GRADIENTSIGNAL_API LevelsGradientComponent(const LevelsGradientConfig& configuration);
        LevelsGradientComponent() = default;
        ~LevelsGradientComponent() = default;

        //////////////////////////////////////////////////////////////////////////
        // AZ::Component interface implementation
        GRADIENTSIGNAL_API void Activate() override;
        GRADIENTSIGNAL_API void Deactivate() override;
        GRADIENTSIGNAL_API bool ReadInConfig(const AZ::ComponentConfig* baseConfig) override;
        GRADIENTSIGNAL_API bool WriteOutConfig(AZ::ComponentConfig* outBaseConfig) const override;

        //////////////////////////////////////////////////////////////////////////
        // GradientRequestBus
        GRADIENTSIGNAL_API float GetValue(const GradientSampleParams& sampleParams) const override;
        GRADIENTSIGNAL_API void GetValues(AZStd::span<const AZ::Vector3> positions, AZStd::span<float> outValues) const override;
        GRADIENTSIGNAL_API bool IsEntityInHierarchy(const AZ::EntityId& entityId) const override;

    protected:
        //////////////////////////////////////////////////////////////////////////
        // LevelsGradientRequestBus
        GRADIENTSIGNAL_API float GetInputMin() const override;
        GRADIENTSIGNAL_API void SetInputMin(float value) override;

        GRADIENTSIGNAL_API float GetInputMid() const override;
        GRADIENTSIGNAL_API void SetInputMid(float value) override;

        GRADIENTSIGNAL_API float GetInputMax() const override;
        GRADIENTSIGNAL_API void SetInputMax(float value) override;

        GRADIENTSIGNAL_API float GetOutputMin() const override;
        GRADIENTSIGNAL_API void SetOutputMin(float value) override;

        GRADIENTSIGNAL_API float GetOutputMax() const override;
        GRADIENTSIGNAL_API void SetOutputMax(float value) override;

        GRADIENTSIGNAL_API GradientSampler& GetGradientSampler() override;

    private:
        LevelsGradientConfig m_configuration;
        LmbrCentral::DependencyMonitor m_dependencyMonitor;
        mutable AZStd::shared_mutex m_queryMutex;
    };
}
