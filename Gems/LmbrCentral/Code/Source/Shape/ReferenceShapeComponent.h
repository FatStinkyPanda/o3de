/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <LmbrCentral/LmbrCentralAPI.h>

#include <AzCore/Component/Component.h>
#include <AzCore/Component/EntityBus.h>
#include <AzCore/Component/TransformBus.h>
#include <AzCore/std/parallel/shared_mutex.h>
#include <LmbrCentral/Shape/ShapeComponentBus.h>
#include <LmbrCentral/Shape/ReferenceShapeComponentBus.h>

namespace LmbrCentral
{
    template<typename, typename>
    class EditorWrappedComponentBase;

    class ReferenceShapeConfig
        : public AZ::ComponentConfig
    {
    public:
        AZ_CLASS_ALLOCATOR(ReferenceShapeConfig, AZ::SystemAllocator);
        AZ_RTTI(ReferenceShapeConfig, "{3E49974D-2EE0-4AF9-92B9-229A22B515C3}", AZ::ComponentConfig);
        static void Reflect(AZ::ReflectContext* context);

        AZ::EntityId m_shapeEntityId;
    };

    inline constexpr AZ::TypeId ReferenceShapeComponentTypeId{ "{EB9C6DC1-900F-4CE8-AA00-81361127063A}" };

    /**
    * allows reference and reuse of shape entities
    */
    class ReferenceShapeComponent
        : public AZ::Component
        , private AZ::EntityBus::Handler
        , private AZ::TransformNotificationBus::Handler
        , private LmbrCentral::ShapeComponentNotificationsBus::Handler
        , private LmbrCentral::ShapeComponentRequestsBus::Handler
        , private ReferenceShapeRequestBus::Handler
    {
    public:
        template<typename, typename> friend class LmbrCentral::EditorWrappedComponentBase;
        AZ_COMPONENT(ReferenceShapeComponent, ReferenceShapeComponentTypeId);
        LMBRCENTRAL_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        LMBRCENTRAL_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        LMBRCENTRAL_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

        LMBRCENTRAL_API ReferenceShapeComponent(const ReferenceShapeConfig& configuration);
        ReferenceShapeComponent() = default;
        ~ReferenceShapeComponent() = default;

        //////////////////////////////////////////////////////////////////////////
        // AZ::Component interface implementation
        LMBRCENTRAL_API void Activate() override;
        LMBRCENTRAL_API void Deactivate() override;
        LMBRCENTRAL_API bool ReadInConfig(const AZ::ComponentConfig* baseConfig) override;
        LMBRCENTRAL_API bool WriteOutConfig(AZ::ComponentConfig* outBaseConfig) const override;

        ////////////////////////////////////////////////////////////////////////
        // EntityEvents
        LMBRCENTRAL_API void OnEntityActivated(const AZ::EntityId& entityId) override;
        LMBRCENTRAL_API void OnEntityDeactivated(const AZ::EntityId& entityId) override;

        //////////////////////////////////////////////////////////////////////////
        // TransformNotificationBus
        LMBRCENTRAL_API void OnTransformChanged(const AZ::Transform& local, const AZ::Transform& world) override;

        ////////////////////////////////////////////////////////////////////////
        // LmbrCentral::ShapeComponentNotificationsBus
        LMBRCENTRAL_API void OnShapeChanged(LmbrCentral::ShapeComponentNotifications::ShapeChangeReasons reasons) override;

        //////////////////////////////////////////////////////////////////////////
        // ShapeComponentRequestsBus
        LMBRCENTRAL_API AZ::Crc32 GetShapeType() const override;
        LMBRCENTRAL_API AZ::Aabb GetEncompassingAabb() const override;
        LMBRCENTRAL_API void GetTransformAndLocalBounds(AZ::Transform& transform, AZ::Aabb& bounds) const override;
        LMBRCENTRAL_API bool IsPointInside(const AZ::Vector3& point) const override;
        LMBRCENTRAL_API float DistanceFromPoint(const AZ::Vector3& point) const override;
        LMBRCENTRAL_API float DistanceSquaredFromPoint(const AZ::Vector3& point) const override;
        LMBRCENTRAL_API AZ::Vector3 GenerateRandomPointInside(AZ::RandomDistributionType randomDistribution) const override;
        LMBRCENTRAL_API bool IntersectRay(const AZ::Vector3& src, const AZ::Vector3& dir, float& distance) const override;

    protected:
        //////////////////////////////////////////////////////////////////////////
        // ReferenceShapeRequestsBus
        LMBRCENTRAL_API AZ::EntityId GetShapeEntityId() const override;
        LMBRCENTRAL_API void SetShapeEntityId(AZ::EntityId entityId) override;

    private:
        ReferenceShapeConfig m_configuration;
        mutable AZStd::shared_mutex m_mutex; //!< Mutex to allow multiple readers but single writer for efficient thread safety
        bool m_allowNotifications = true; //!< temporarily disable sending notifications to avoid redundancies

        bool AllowRequest() const;
        bool AllowNotification() const;
        void SetupDependencies();
    };
}
