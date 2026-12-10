/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <LmbrCentral/LmbrCentralAPI.h>

#include <AzCore/Math/Transform.h>
#include <AzCore/Component/EntityBus.h>
#include <AzCore/Component/Component.h>
#include <AzCore/Component/TransformBus.h>
#include <LmbrCentral/Shape/ShapeComponentBus.h>
#include <LmbrCentral/Shape/CompoundShapeComponentBus.h>

namespace LmbrCentral
{
    class CompoundShapeComponent
        : public AZ::Component
        , private ShapeComponentRequestsBus::Handler
        , private ShapeComponentNotificationsBus::MultiHandler
        , private CompoundShapeComponentRequestsBus::Handler
        , public AZ::EntityBus::MultiHandler
    {
    public:
        friend class EditorCompoundShapeComponent;

        AZ_COMPONENT(CompoundShapeComponent, "{C0C817DE-843F-44C8-9FC1-989CDE66B662}");

        CompoundShapeComponent() : 
            m_currentlyActiveChildren(0)
        {}

        // AZ::Component interface implementation
        LMBRCENTRAL_API void Activate() override;
        LMBRCENTRAL_API void Deactivate() override;
        
        // ShapeComponent::Handler implementation
        AZ::Crc32 GetShapeType() const override
        {
            return AZ::Crc32("Compound");
        }

        LMBRCENTRAL_API AZ::Aabb GetEncompassingAabb() const override;
        LMBRCENTRAL_API void GetTransformAndLocalBounds(AZ::Transform& transform, AZ::Aabb& bounds) const override;
        LMBRCENTRAL_API bool IsPointInside(const AZ::Vector3& point) const override;
        LMBRCENTRAL_API float DistanceSquaredFromPoint(const AZ::Vector3& point) const override;
        LMBRCENTRAL_API bool IntersectRay(const AZ::Vector3& src, const AZ::Vector3& dir, float& distance) const override;
        
        // CompoundShapeComponentRequestsBus::Handler implementation
        const CompoundShapeConfiguration& GetCompoundShapeConfiguration() const override
        {
            return m_configuration;
        }

        // EntityEvents
        LMBRCENTRAL_API void OnEntityActivated(const AZ::EntityId&) override;
        LMBRCENTRAL_API void OnEntityDeactivated(const AZ::EntityId&) override;

        // ShapeComponentNotificationsBus::MultiHandler
        LMBRCENTRAL_API void OnShapeChanged(ShapeComponentNotifications::ShapeChangeReasons) override;
    
    protected:
        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided)
        {
            provided.push_back(AZ_CRC_CE("ShapeService"));
            provided.push_back(AZ_CRC_CE("CompoundShapeService"));
        }

        static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible)
        {
            incompatible.push_back(AZ_CRC_CE("ShapeService"));
            incompatible.push_back(AZ_CRC_CE("CompoundShapeService"));
            incompatible.push_back(AZ_CRC_CE("NonUniformScaleService"));
        }

        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

    private:
        CompoundShapeConfiguration m_configuration; ///< Stores configuration for this component.
        int m_currentlyActiveChildren; ///< Number of compound shape children shape entities that are currently active.
    };
} // namespace LmbrCentral
