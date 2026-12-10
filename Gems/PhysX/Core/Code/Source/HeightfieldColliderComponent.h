/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <PhysX/PhysXAPI.h>

#include <AzCore/Component/Component.h>

#include <AzFramework/Physics/CollisionBus.h>
#include <AzFramework/Physics/Components/SimulatedBodyComponentBus.h>
#include <AzFramework/Physics/HeightfieldProviderBus.h>

#include <PhysX/ColliderComponentBus.h>
#include <PhysX/ColliderShapeBus.h>
#include <PhysX/HeightFieldAsset.h>
#include <AzCore/Asset/AssetCommon.h>

#include <Source/HeightfieldCollider.h>

namespace AzPhysics
{
    struct SimulatedBody;
}

namespace PhysX
{
    class StaticRigidBody;

    //! Component that provides a Heightfield Collider.
    //! It covers the static rigid body functionality as well, but it can be refactored out
    //! once EditorStaticRigidBodyComponent handles the creation of the simulated body.
    //! 
    //! The heightfield collider is a bit different from the other shape colliders in that it gets the heightfield data from a
    //! HeightfieldProvider, which can control position, rotation, size, and even change its data at runtime.
    //! Due to these differences, this component directly implements the collider instead of using BaseColliderComponent.
    class HeightfieldColliderComponent
        : public AZ::Component
        , public ColliderComponentRequestBus::Handler
        , protected Physics::CollisionFilteringRequestBus::Handler
        , private AZ::Data::AssetBus::Handler
    {
    public:
        using Configuration = Physics::HeightfieldShapeConfiguration;
        AZ_COMPONENT(HeightfieldColliderComponent, "{9A42672C-281A-4CE8-BFDD-EAA1E0FCED76}");
        PHYSX5_API static void Reflect(AZ::ReflectContext* context);

        HeightfieldColliderComponent() = default;
        PHYSX5_API ~HeightfieldColliderComponent() override;

        PHYSX5_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        PHYSX5_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
        PHYSX5_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);

        PHYSX5_API void Activate() override;

        void InitHeightfieldCollider(HeightfieldCollider::DataSource heightfieldDataSource);

        PHYSX5_API void Deactivate() override;

        PHYSX5_API void SetColliderConfiguration(const Physics::ColliderConfiguration& colliderConfig);
        PHYSX5_API void SetBakedHeightfieldAsset(const AZ::Data::Asset<Pipeline::HeightFieldAsset>& heightfieldAsset);

        PHYSX5_API void BlockOnPendingJobs();

    protected:
        // ColliderComponentRequestBus
        PHYSX5_API AzPhysics::ShapeColliderPairList GetShapeConfigurations() override;
        PHYSX5_API AZStd::vector<AZStd::shared_ptr<Physics::Shape>> GetShapes() override;

        // CollisionFilteringRequestBus
        PHYSX5_API void SetCollisionLayer(const AZStd::string& layerName, AZ::Crc32 filterTag) override;
        PHYSX5_API AZStd::string GetCollisionLayerName() override;
        PHYSX5_API void SetCollisionGroup(const AZStd::string& groupName, AZ::Crc32 filterTag) override;
        PHYSX5_API AZStd::string GetCollisionGroupName() override;
        PHYSX5_API void ToggleCollisionLayer(const AZStd::string& layerName, AZ::Crc32 filterTag, bool enabled) override;

        // AZ::Data::AssetBus::Handler overrides ...
        PHYSX5_API void OnAssetReady(AZ::Data::Asset<AZ::Data::AssetData> asset);
        void OnAssetReload(AZ::Data::Asset<AZ::Data::AssetData> asset);
        PHYSX5_API void OnAssetError(AZ::Data::Asset<AZ::Data::AssetData> asset);

    private:
        AZStd::shared_ptr<Physics::Shape> GetHeightfieldShape();

        //! Stores collision layers, whether the collider is a trigger, etc.
        AZStd::shared_ptr<Physics::ColliderConfiguration> m_colliderConfig{ aznew Physics::ColliderConfiguration() };
        //! Stores all of the cached information for the heightfield shape.
        AZStd::shared_ptr<Physics::HeightfieldShapeConfiguration> m_shapeConfig{ aznew Physics::HeightfieldShapeConfiguration() };
        //! Contains all of the runtime logic for creating / updating / destroying the heightfield collider.
        AZStd::unique_ptr<HeightfieldCollider> m_heightfieldCollider;
        AZ::Data::Asset<Pipeline::HeightFieldAsset> m_bakedHeightfieldAsset;

    };
} // namespace PhysX
