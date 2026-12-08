/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <EMotionFX/Source/EMotionFXConfig.h>

#include <AzCore/Outcome/Outcome.h>
#include <AzFramework/Physics/AnimationConfiguration.h>
#include <AzFramework/Physics/Character.h>
#include <AzFramework/Physics/Ragdoll.h>


namespace AZ
{
    class ReflectContext;
}

namespace EMotionFX
{
    class Actor;
    class Node;
    class Skeleton;

    class PhysicsSetup
    {
    public:
        AZ_RTTI(PhysicsSetup, "{4749DFCB-5CBE-434D-9551-34F4C0CCA428}")
        AZ_CLASS_ALLOCATOR_DECL

        PhysicsSetup() = default;
        virtual ~PhysicsSetup() = default;

        EMFX_API Physics::CharacterColliderConfiguration& GetHitDetectionConfig();
        EMFX_API Physics::RagdollConfiguration& GetRagdollConfig();
        EMFX_API const Physics::RagdollConfiguration& GetRagdollConfig() const;

        EMFX_API Physics::AnimationConfiguration& GetConfig();

        enum ColliderConfigType
        {
            HitDetection = 0,
            Ragdoll = 1,
            Cloth = 2,
            SimulatedObjectCollider = 3,
            Unknown = 4
        };
        EMFX_API static const char* GetStringForColliderConfigType(ColliderConfigType configType);
        EMFX_API static const char* GetVisualNameForColliderConfigType(ColliderConfigType configType);
        static ColliderConfigType GetColliderConfigTypeFromString(const AZStd::string& configTypeString);
        EMFX_API Physics::CharacterColliderConfiguration* GetColliderConfigByType(ColliderConfigType configType);

        EMFX_API const Node* FindRagdollParentNode(const Node* node) const;

        EMFX_API Physics::CharacterColliderConfiguration& GetClothConfig();
        EMFX_API const Physics::CharacterColliderConfiguration& GetClothConfig() const;
        EMFX_API Physics::CharacterColliderConfiguration& GetSimulatedObjectColliderConfig();
        EMFX_API const Physics::CharacterColliderConfiguration& GetSimulatedObjectColliderConfig() const;

        void LogRagdollConfig(Actor* actor, const char* title);

        void OptimizeForServer();

        static AZ::Outcome<AzPhysics::ShapeColliderPair> CreateColliderByType(const AZ::TypeId& typeId);
        static AZ::Outcome<AzPhysics::ShapeColliderPair> CreateColliderByType(const AZ::TypeId& typeId, AZStd::string& outResult);
        static void AutoSizeCollider(AzPhysics::ShapeColliderPair& collider, const Actor* actor, const Node* node);

        EMFX_API static void Reflect(AZ::ReflectContext* context);

    private:
        static const char* s_colliderConfigTypeVisualNames[5];

        Physics::AnimationConfiguration m_config;
    };

    //! Computes an estimate of the direction of the bone, based on a weighted average of the bone's children,
    //! or pointing away from the parent in the case where there are no children.
    EMFX_API AZ::Vector3 GetBoneDirection(const Skeleton* skeleton, const Node* node);
} // namespace EMotionFX
