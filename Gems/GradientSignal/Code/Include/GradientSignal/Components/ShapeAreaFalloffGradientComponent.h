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
#include <AzCore/Component/EntityBus.h>
#include <AzCore/std/parallel/shared_mutex.h>
#include <GradientSignal/Ebuses/GradientRequestBus.h>
#include <GradientSignal/Ebuses/ShapeAreaFalloffGradientRequestBus.h>
#include <GradientSignal/GradientSampler.h>
#include <LmbrCentral/Dependency/DependencyMonitor.h>
#include <LmbrCentral/Shape/ShapeComponentBus.h>

namespace LmbrCentral
{
    template<typename, typename>
    class EditorWrappedComponentBase;
}

namespace GradientSignal
{
    class ShapeAreaFalloffGradientConfig
        : public AZ::ComponentConfig
    {
    public:
        AZ_CLASS_ALLOCATOR(ShapeAreaFalloffGradientConfig, AZ::SystemAllocator);
        AZ_RTTI(ShapeAreaFalloffGradientConfig, "{8FB7C786-D8A7-41C4-A703-020020EB4A4F}", AZ::ComponentConfig);
        static void Reflect(AZ::ReflectContext* context);

        AZ::EntityId m_shapeEntityId;
        float m_falloffWidth = 1.0f;
        FalloffType m_falloffType = FalloffType::Outer;
        bool m_is3dFalloff = false;
    };

    inline constexpr AZ::TypeId ShapeAreaFalloffGradientComponentTypeId{ "{F32A108B-7612-4AC2-B436-96DDDCE9E70B}" };

    /**
    * calculates a gradient value based on distance from a shapes surface
    */      
    class ShapeAreaFalloffGradientComponent
        : public AZ::Component
        , private GradientRequestBus::Handler
        , private ShapeAreaFalloffGradientRequestBus::Handler
        , private LmbrCentral::ShapeComponentNotificationsBus::Handler
        , private AZ::EntityBus::Handler
    {
    public:
        template<typename, typename> friend class LmbrCentral::EditorWrappedComponentBase;
        AZ_COMPONENT(ShapeAreaFalloffGradientComponent, ShapeAreaFalloffGradientComponentTypeId);
        GRADIENTSIGNAL_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        GRADIENTSIGNAL_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        GRADIENTSIGNAL_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        GRADIENTSIGNAL_API static void Reflect(AZ::ReflectContext* context);

        GRADIENTSIGNAL_API ShapeAreaFalloffGradientComponent(const ShapeAreaFalloffGradientConfig& configuration);
        ShapeAreaFalloffGradientComponent() = default;
        ~ShapeAreaFalloffGradientComponent() = default;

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

    protected:
        ////////////////////////////////////////////////////////////////////////
        // EntityEvents
        GRADIENTSIGNAL_API void OnEntityActivated(const AZ::EntityId& entityId) override;
        GRADIENTSIGNAL_API void OnEntityDeactivated(const AZ::EntityId& entityId) override;

        ////////////////////////////////////////////////////////////////////////
        // LmbrCentral::ShapeComponentNotificationsBus
        GRADIENTSIGNAL_API void OnShapeChanged(LmbrCentral::ShapeComponentNotifications::ShapeChangeReasons reasons) override;

        //////////////////////////////////////////////////////////////////////////
        // ShapeAreaFalloffGradientRequestBus
        GRADIENTSIGNAL_API AZ::EntityId GetShapeEntityId() const override;
        GRADIENTSIGNAL_API void SetShapeEntityId(AZ::EntityId entityId) override;

        GRADIENTSIGNAL_API float GetFalloffWidth() const override;
        GRADIENTSIGNAL_API void SetFalloffWidth(float falloffWidth) override;

        GRADIENTSIGNAL_API FalloffType GetFalloffType() const override;
        GRADIENTSIGNAL_API void SetFalloffType(FalloffType type) override;

        GRADIENTSIGNAL_API bool Get3dFalloff() const override;
        GRADIENTSIGNAL_API void Set3dFalloff(bool is3dFalloff) override;

        void CacheShapeBounds();

        void NotifyRegionChanged(const AZ::Aabb& region);

    private:
        ShapeAreaFalloffGradientConfig m_configuration;
        mutable AZStd::shared_mutex m_queryMutex;
        AZ::Vector3 m_cachedShapeCenter;
        AZ::Aabb m_cachedShapeBounds;
    };
}
