/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <PhysX/PhysXAPI.h>

#include <PhysX/MeshColliderComponentBus.h>
#include <Source/BaseColliderComponent.h>

namespace PhysX
{
    class MeshColliderComponent
        : public BaseColliderComponent
        , public MeshColliderComponentRequestsBus::Handler
        , public AZ::Data::AssetBus::MultiHandler
    {
    public:
        AZ_COMPONENT(MeshColliderComponent, "{F3C7996A-F9B8-4AFD-B2A1-6DE971EFDA11}", BaseColliderComponent);
        PHYSX5_API static void Reflect(AZ::ReflectContext* context);

        MeshColliderComponent() = default;
        ~MeshColliderComponent() override = default;

        // AZ::Component
        PHYSX5_API void Activate() override;
        PHYSX5_API void Deactivate() override;

        // AZ::Data::AssetBus::Handler
        PHYSX5_API void OnAssetReady(AZ::Data::Asset<AZ::Data::AssetData> asset) override;
        PHYSX5_API void OnAssetReloaded(AZ::Data::Asset<AZ::Data::AssetData> asset) override;

        // MeshColliderComponentRequestsBus
        PHYSX5_API AZ::Data::Asset<Pipeline::MeshAsset> GetMeshAsset() const override;
        PHYSX5_API void SetMeshAsset(const AZ::Data::AssetId& id) override;

        // BaseColliderComponent
        PHYSX5_API void UpdateScaleForShapeConfigs() override;

    protected:
        void UpdateMeshAsset();

        Physics::ColliderConfiguration* m_colliderConfiguration = nullptr;
        Physics::PhysicsAssetShapeConfiguration* m_shapeConfiguration = nullptr;
    };
} // namespace PhysX
