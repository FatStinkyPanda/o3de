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
#include <LmbrCentral/Shape/DiskShapeComponentBus.h>

namespace AzFramework
{
    class DebugDisplayRequests;
}

namespace LmbrCentral
{
    struct ShapeDrawParams;

    //! Provide DiskShape functionality.
    class DiskShape
        : public ShapeComponentRequestsBus::Handler
        , public DiskShapeComponentRequestBus::Handler
        , public AZ::TransformNotificationBus::Handler
    {
    public:
        AZ_CLASS_ALLOCATOR(DiskShape, AZ::SystemAllocator)
        AZ_RTTI(DiskShape, "{21E75068-3E05-4DD2-981A-DAEB0B1A9BC4}")

        static void Reflect(AZ::ReflectContext* context);

        LMBRCENTRAL_API void Activate(AZ::EntityId entityId);
        LMBRCENTRAL_API void Deactivate();
        LMBRCENTRAL_API void InvalidateCache(InvalidateShapeCacheReason reason);

        // ShapeComponentRequestsBus
        AZ::Crc32 GetShapeType() const override { return AZ_CRC_CE("DiskShape"); }
        LMBRCENTRAL_API AZ::Aabb GetEncompassingAabb() const override;
        LMBRCENTRAL_API void GetTransformAndLocalBounds(AZ::Transform& transform, AZ::Aabb& bounds) const override;
        LMBRCENTRAL_API bool IsPointInside(const AZ::Vector3& point) const  override;
        LMBRCENTRAL_API float DistanceSquaredFromPoint(const AZ::Vector3& point) const override;
        LMBRCENTRAL_API bool IntersectRay(const AZ::Vector3& src, const AZ::Vector3& dir, float& distance) const override;

        // DiskShapeComponentRequestBus
        LMBRCENTRAL_API const DiskShapeConfig& GetDiskConfiguration() const override;
        LMBRCENTRAL_API void SetRadius(float radius) override;
        LMBRCENTRAL_API float GetRadius() const override;
        LMBRCENTRAL_API const AZ::Vector3& GetNormal() const override;

        // AZ::TransformNotificationBus
        LMBRCENTRAL_API void OnTransformChanged(const AZ::Transform& local, const AZ::Transform& world) override;

        void SetDiskConfiguration(const DiskShapeConfig& diskShapeConfig);
        LMBRCENTRAL_API const AZ::Transform& GetCurrentTransform() const;

    protected:

        friend class EditorDiskShapeComponent;
        LMBRCENTRAL_API ShapeComponentConfig& ModifyShapeComponent();

    private:
        //! Runtime data - cache potentially expensive operations.
        class DiskIntersectionDataCache
            : public IntersectionTestDataCache<DiskShapeConfig>
        {
            LMBRCENTRAL_API void UpdateIntersectionParamsImpl(
                const AZ::Transform& currentTransform, const DiskShapeConfig& configuration,
                const AZ::Vector3& currentNonUniformScale = AZ::Vector3::CreateOne()) override;

            friend class DiskShape;

            AZ::Vector3 m_position; ///< Position of the center of the disk.
            AZ::Vector3 m_normal; ///< normal of the disk.
            float m_radius = 0.0f; ///< Radius of the disk (including entity scale).
        };

        DiskShapeConfig m_diskShapeConfig; ///< Underlying disk configuration.
        mutable DiskIntersectionDataCache m_intersectionDataCache; ///< Caches transient intersection data.
        AZ::Transform m_currentTransform; ///< Caches the current world transform.
        AZ::EntityId m_entityId; ///< The Id of the entity the shape is attached to.
        mutable AZStd::shared_mutex m_mutex; ///< Mutex to allow multiple readers but single writer for efficient thread safety
    };

    LMBRCENTRAL_API void DrawDiskShape(
        const ShapeDrawParams& shapeDrawParams, const DiskShapeConfig& diskShapeConfig,
        AzFramework::DebugDisplayRequests& debugDisplay);

} // namespace LmbrCentral
