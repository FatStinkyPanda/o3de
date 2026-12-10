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
#include <PhysXCharacters/Components/CharacterControllerComponent.h>
#include <PhysX/CharacterGameplayBus.h>

namespace PhysX
{
    //! Configuration for storing character gameplay settings.
    class CharacterGameplayConfiguration
    {
    public:
        AZ_CLASS_ALLOCATOR(CharacterGameplayConfiguration, AZ::SystemAllocator);
        AZ_TYPE_INFO(CharacterGameplayConfiguration, "{A9E559C7-9436-462A-8A5D-304ACFFC7F90}");
        static void Reflect(AZ::ReflectContext* context);

        float m_gravityMultiplier = 1.0f; //!< Multiplier to be combined with world gravity setting when applying gravity to character.
        float m_groundDetectionBoxHeight = 0.02f; //!< Vertical size of box to use when testing for ground contact.
    };

    //! Character Gameplay Component.
    //! Gameplay behavior is likely to be highly game dependent. This component is provided as an example to work
    //! alongside the PhysX Character Controller Component to give more intuitive behavior out of the box, but keep
    //! things separate to make it easier for users to modify or replace the game specific logic.
    //! For example, the Character Gameplay Component demonstrates one approach to allow the character to be affected
    //! by gravity, which is not intrinsic behavior since the PhysX character controller is kinematic rather than
    //! dynamic.
    class CharacterGameplayComponent
        : public AZ::Component
        , public CharacterGameplayRequestBus::Handler
    {
    public:
        AZ_COMPONENT(CharacterGameplayComponent, "{7F17120F-B9E7-4E50-AC6B-C84491DC7508}");

        PHYSX5_API static void Reflect(AZ::ReflectContext* context);

        CharacterGameplayComponent() = default;
        PHYSX5_API CharacterGameplayComponent(const CharacterGameplayConfiguration& config);
        ~CharacterGameplayComponent() = default;

        PHYSX5_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        PHYSX5_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
        PHYSX5_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
        PHYSX5_API static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);

        // CharacterGameplayRequestBus
        PHYSX5_API bool IsOnGround() const override;
        PHYSX5_API float GetGravityMultiplier() const override;
        PHYSX5_API void SetGravityMultiplier(float gravityMultiplier) override;
        PHYSX5_API float GetGroundDetectionBoxHeight() const override;
        PHYSX5_API void SetGroundDetectionBoxHeight(float groundDetectionBoxHeight) override;
        PHYSX5_API AZ::Vector3 GetFallingVelocity() const override;
        PHYSX5_API void SetFallingVelocity(const AZ::Vector3& fallingVelocity) override;

    protected:
        // AZ::Component
        PHYSX5_API void Init() override;
        PHYSX5_API void Activate() override;
        PHYSX5_API void Deactivate() override;

    private:
        void OnSceneSimulationStart(float physicsTimestep);
        void OnGravityChanged(const AZ::Vector3& gravity);
        void ApplyGravity(float deltaTime);
        void DetermineCachedGroundState() const;

        float m_gravityMultiplier = 1.0f;
        AZ::Vector3 m_gravity = AZ::Vector3::CreateZero();
        AZ::Vector3 m_fallingVelocity = AZ::Vector3::CreateZero();
        float m_groundDetectionBoxHeight = 0.02f; //!< Vertical size of box to use when testing for ground contact.

        AzPhysics::SceneEvents::OnSceneSimulationStartHandler m_sceneSimulationStartHandler;
        AzPhysics::SceneEvents::OnSceneGravityChangedEvent::Handler m_onGravityChangedHandler;
    };
} // namespace PhysX
