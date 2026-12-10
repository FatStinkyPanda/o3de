/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <LmbrCentral/LmbrCentralAPI.h>

#include <AzCore/Component/TransformBus.h>
#include <AzCore/std/parallel/shared_mutex.h>
#include <LmbrCentral/Shape/ShapeComponentBus.h>
#include <LmbrCentral/Shape/SphereShapeComponentBus.h>

namespace AzFramework
{
    class DebugDisplayRequests;
}

namespace LmbrCentral
{
    struct ShapeDrawParams;

    /// Provide SphereShape functionality.
    class SphereShape
        : public ShapeComponentRequestsBus::Handler
        , public SphereShapeComponentRequestsBus::Handler
        , public AZ::TransformNotificationBus::Handler
    {
    public:
        AZ_CLASS_ALLOCATOR(SphereShape, AZ::SystemAllocator)
        AZ_RTTI(SphereShape, "{FC63856F-318C-406A-AF3A-FDFF448D850A}")

        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

        LMBRCENTRAL_API void Activate(AZ::EntityId entityId);
        LMBRCENTRAL_API void Deactivate();
        LMBRCENTRAL_API void InvalidateCache(InvalidateShapeCacheReason reason);

        // ShapeComponentRequestsBus::Handler
        AZ::Crc32 GetShapeType() const override { return AZ_CRC_CE("Sphere"); }
        LMBRCENTRAL_API AZ::Aabb GetEncompassingAabb() const override;
        LMBRCENTRAL_API void GetTransformAndLocalBounds(AZ::Transform& transform, AZ::Aabb& bounds) const override;
        LMBRCENTRAL_API bool IsPointInside(const AZ::Vector3& point) const  override;
        LMBRCENTRAL_API float DistanceSquaredFromPoint(const AZ::Vector3& point) const override;
        LMBRCENTRAL_API bool IntersectRay(const AZ::Vector3& src, const AZ::Vector3& dir, float& distance) const override;
        LMBRCENTRAL_API AZ::Vector3 GetTranslationOffset() const override;
        LMBRCENTRAL_API void SetTranslationOffset(const AZ::Vector3& translationOffset) override;

        // SphereShapeComponentRequestsBus::Handler
        const SphereShapeConfig& GetSphereConfiguration() const override { return m_sphereShapeConfig; }
        LMBRCENTRAL_API void SetRadius(float radius) override;
        LMBRCENTRAL_API float GetRadius() const override;

        // AZ::TransformNotificationBus::Handler
        LMBRCENTRAL_API void OnTransformChanged(const AZ::Transform& local, const AZ::Transform& world) override;

        void SetSphereConfiguration(const SphereShapeConfig& sphereShapeConfig) { m_sphereShapeConfig = sphereShapeConfig; }
        const AZ::Transform& GetCurrentTransform() const { return m_currentTransform; }

    protected:

        friend class EditorSphereShapeComponent;
        ShapeComponentConfig& ModifyShapeComponent() { return m_sphereShapeConfig; }

    private:
        /// Runtime data - cache potentially expensive operations.
        class SphereIntersectionDataCache
            : public IntersectionTestDataCache<SphereShapeConfig>
        {
            LMBRCENTRAL_API void UpdateIntersectionParamsImpl(
                const AZ::Transform& currentTransform, const SphereShapeConfig& configuration,
                const AZ::Vector3& currentNonUniformScale = AZ::Vector3::CreateOne()) override;

            friend class SphereShape;
            
            AZ::Vector3 m_position; ///< Position of the center of the sphere.
            float m_radius = 0.0f; ///< Radius of the sphere (including entity scale).
        };

        SphereShapeConfig m_sphereShapeConfig; ///< Underlying sphere configuration.
        mutable SphereIntersectionDataCache m_intersectionDataCache; ///< Caches transient intersection data.
        AZ::Transform m_currentTransform; ///< Caches the current world transform.
        AZ::EntityId m_entityId; ///< The Id of the entity the shape is attached to.
        mutable AZStd::shared_mutex m_mutex; ///< Mutex to allow multiple readers but single writer for efficient thread safety
    };

    LMBRCENTRAL_API void DrawSphereShape(
        const ShapeDrawParams& shapeDrawParams, const SphereShapeConfig& sphereShapeConfig,
        AzFramework::DebugDisplayRequests& debugDisplay);

} // namespace LmbrCentral
