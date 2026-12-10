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
#include <LmbrCentral/Shape/CapsuleShapeComponentBus.h>

namespace LmbrCentral
{
    extern LMBRCENTRAL_API const AZ::u32 g_capsuleDebugShapeSides;
    extern LMBRCENTRAL_API const AZ::u32 g_capsuleDebugShapeCapSegments;

    class CapsuleShape
        : public ShapeComponentRequestsBus::Handler
        , public CapsuleShapeComponentRequestsBus::Handler
        , public AZ::TransformNotificationBus::Handler
    {
    public:
        AZ_CLASS_ALLOCATOR(CapsuleShape, AZ::SystemAllocator)
        AZ_RTTI(CapsuleShape, "{5184EF7A-CD81-4A04-BBF3-86BDAB726E67}")

        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

        LMBRCENTRAL_API void Activate(AZ::EntityId entityId);
        LMBRCENTRAL_API void Deactivate();
        LMBRCENTRAL_API void InvalidateCache(InvalidateShapeCacheReason reason);

        // ShapeComponentRequestsBus::Handler
        AZ::Crc32 GetShapeType() const override { return AZ_CRC_CE("Capsule"); }
        LMBRCENTRAL_API AZ::Aabb GetEncompassingAabb() const override;
        LMBRCENTRAL_API void GetTransformAndLocalBounds(AZ::Transform& transform, AZ::Aabb& bounds) const override;
        LMBRCENTRAL_API bool IsPointInside(const AZ::Vector3& point) const override;
        LMBRCENTRAL_API float DistanceSquaredFromPoint(const AZ::Vector3& point) const override;
        LMBRCENTRAL_API bool IntersectRay(const AZ::Vector3& src, const AZ::Vector3& dir, float& distance) const override;
        LMBRCENTRAL_API AZ::Vector3 GetTranslationOffset() const override;
        LMBRCENTRAL_API void SetTranslationOffset(const AZ::Vector3& translationOffset) override;

        // CapsuleShapeComponentRequestsBus::Handler
        const CapsuleShapeConfig& GetCapsuleConfiguration() const override { return m_capsuleShapeConfig; }
        LMBRCENTRAL_API void SetHeight(float height) override;
        LMBRCENTRAL_API void SetRadius(float radius) override;
        LMBRCENTRAL_API CapsuleInternalEndPoints GetCapsulePoints() const override;
        LMBRCENTRAL_API float GetHeight() const override;
        LMBRCENTRAL_API float GetRadius() const override;

        // AZ::TransformNotificationBus::Handler
        LMBRCENTRAL_API void OnTransformChanged(const AZ::Transform& local, const AZ::Transform& world) override;

        void SetCapsuleConfiguration(const CapsuleShapeConfig& capsuleShapeConfig) { m_capsuleShapeConfig = capsuleShapeConfig; }
        const AZ::Transform& GetCurrentTransform() const { return m_currentTransform; }

    protected:

        friend class EditorCapsuleShapeComponent;
        CapsuleShapeConfig& ModifyCapsuleConfiguration() { return m_capsuleShapeConfig; }

    private:
        /// Runtime data - cache potentially expensive operations.
        class CapsuleIntersectionDataCache : public IntersectionTestDataCache<CapsuleShapeConfig>
        {
            LMBRCENTRAL_API void UpdateIntersectionParamsImpl(
                const AZ::Transform& currentTransform, const CapsuleShapeConfig& configuration,
                const AZ::Vector3& currentNonUniformScale = AZ::Vector3::CreateOne()) override;

            friend class CapsuleShape;

            AZ::Vector3 m_basePlaneCenterPoint; ///< The base end-point of the cylinder inside the capsule.
            AZ::Vector3 m_topPlaneCenterPoint; ///< The top end-point of the cylinder inside the capsule.
            AZ::Vector3 m_axisVector; ///< A unit vector along the axis of this capsule (including entity scale).
            float m_internalHeight = 0.0f; ///< Internal height of the cylinder (total height, minus end caps) (including entity scale).
            float m_radius = 0.0f; ///< Radius of the capsule (including entity scale).
            bool m_isSphere = false; ///< Indicates whether the cylinder is actually just a sphere.
        };

        CapsuleShapeConfig m_capsuleShapeConfig; ///< Underlying capsule configuration.
        mutable CapsuleIntersectionDataCache m_intersectionDataCache; ///< Caches transient intersection data.
        AZ::Transform m_currentTransform; ///< Caches the current World transform.
        AZ::EntityId m_entityId; ///< Id of the entity the shape is attached to.
        mutable AZStd::shared_mutex m_mutex; ///< Mutex to allow multiple readers but single writer for efficient thread safety
    };
} // namespace LmbrCentral
