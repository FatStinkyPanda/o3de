/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <PhysX/PhysXAPI.h>

#include <PxPhysicsAPI.h>
#include <Utils.h>
#include <AzFramework/Physics/SimulatedBodies/RigidBody.h>
#include <AzFramework/Physics/Common/PhysicsTypes.h>
#include <PhysX/UserDataTypes.h>

namespace AzPhysics
{
    struct RigidBodyConfiguration;
}

namespace PhysX
{
    class RigidBodyComponent;
    class Shape;

    //! PhysX-specific settings which are not generic enough to be stored in the AzPhysics rigid body configuration.
    class RigidBodyConfiguration
    {
    public:
        AZ_CLASS_ALLOCATOR(RigidBodyConfiguration, AZ::SystemAllocator);
        AZ_RTTI(PhysX::RigidBodyConfiguration, "{006A06B1-E2E9-47DF-A49D-C60CAB3727C4}");

        RigidBodyConfiguration() = default;
        virtual ~RigidBodyConfiguration() = default;

        static void Reflect(AZ::ReflectContext* context);

        AZ::u8 m_solverPositionIterations = 4; //!< Higher values can improve stability at the cost of performance.
        AZ::u8 m_solverVelocityIterations = 1; //!< Higher values can improve stability at the cost of performance.
    };

    AZ_PUSH_DISABLE_WARNING(4996, "-Wdeprecated-declarations")

    /// PhysX specific implementation of generic physics API RigidBody class.
    class RigidBody
        : public AzPhysics::RigidBody
    {
    public:
        friend class RigidBodyComponent;

        AZ_CLASS_ALLOCATOR(RigidBody, AZ::SystemAllocator);
        AZ_RTTI(PhysX::RigidBody, "{30CD41DD-9783-47A1-B935-9E5634238F45}", AzPhysics::RigidBody);

        RigidBody() = default;
        RigidBody(const AzPhysics::RigidBodyConfiguration& configuration);
        PHYSX5_API ~RigidBody();

        static void Reflect(AZ::ReflectContext* context);

        PHYSX5_API AZ::u32 GetShapeCount() const override;
        PHYSX5_API AZStd::shared_ptr<Physics::Shape> GetShape(AZ::u32 index) override;
        PHYSX5_API AZStd::shared_ptr<const Physics::Shape> GetShape(AZ::u32 index) const override;

        PHYSX5_API AZ::Vector3 GetCenterOfMassWorld() const override;
        PHYSX5_API AZ::Vector3 GetCenterOfMassLocal() const override;

        PHYSX5_API AZ::Matrix3x3 GetInertiaWorld() const override;
        PHYSX5_API AZ::Matrix3x3 GetInertiaLocal() const override;
        PHYSX5_API AZ::Matrix3x3 GetInverseInertiaWorld() const override;
        PHYSX5_API AZ::Matrix3x3 GetInverseInertiaLocal() const override;

        PHYSX5_API float GetMass() const override;
        PHYSX5_API float GetInverseMass() const override;
        PHYSX5_API void SetMass(float mass) override;
        PHYSX5_API void SetCenterOfMassOffset(const AZ::Vector3& comOffset) override;
        PHYSX5_API AZ::Vector3 GetLinearVelocity() const override;
        PHYSX5_API void SetLinearVelocity(const AZ::Vector3& velocity) override;
        PHYSX5_API AZ::Vector3 GetAngularVelocity() const override;
        PHYSX5_API void SetAngularVelocity(const AZ::Vector3& angularVelocity) override;
        PHYSX5_API AZ::Vector3 GetLinearVelocityAtWorldPoint(const AZ::Vector3& worldPoint) const override;
        PHYSX5_API void ApplyLinearImpulse(const AZ::Vector3& impulse) override;
        PHYSX5_API void ApplyLinearImpulseAtWorldPoint(const AZ::Vector3& impulse, const AZ::Vector3& worldPoint) override;
        PHYSX5_API void ApplyAngularImpulse(const AZ::Vector3& angularImpulse) override;

        PHYSX5_API bool IsKinematic() const override;
        PHYSX5_API void SetKinematic(bool isKinematic) override;
        PHYSX5_API void SetKinematicTarget(const AZ::Transform& targetPosition) override;

        PHYSX5_API bool IsGravityEnabled() const override;
        PHYSX5_API void SetGravityEnabled(bool enabled) override;
        PHYSX5_API void SetSimulationEnabled(bool enabled) override;
        PHYSX5_API void SetCCDEnabled(bool enabled) override;

        // AzPhysics::SimulatedBody
        PHYSX5_API AZ::Transform GetTransform() const override;
        PHYSX5_API void SetTransform(const AZ::Transform& transform) override;
        PHYSX5_API AZ::Vector3 GetPosition() const override;
        PHYSX5_API AZ::Quaternion GetOrientation() const override;
        PHYSX5_API AZ::Aabb GetAabb() const override;
        PHYSX5_API AZ::EntityId GetEntityId() const override;

        PHYSX5_API AzPhysics::SceneQueryHit RayCast(const AzPhysics::RayCastRequest& request) override;

        // Physics::ReferenceBase
        PHYSX5_API AZ::Crc32 GetNativeType() const override;
        PHYSX5_API void* GetNativePointer() const override;

        // Not in API but needed to support PhysicsComponentBus
        PHYSX5_API float GetLinearDamping() const override;
        PHYSX5_API void SetLinearDamping(float damping) override;
        PHYSX5_API float GetAngularDamping() const override;
        PHYSX5_API void SetAngularDamping(float damping) override;

        //sleeping
        PHYSX5_API bool IsAwake() const override;
        PHYSX5_API void ForceAsleep() override;
        PHYSX5_API void ForceAwake() override;
        PHYSX5_API float GetSleepThreshold() const override;
        PHYSX5_API void SetSleepThreshold(float threshold) override;

        bool ShouldStartAsleep() const { return m_startAsleep; }

        void SetName(const AZStd::string& entityName);
        const AZStd::string& GetName() const;

        PHYSX5_API void AddShape(AZStd::shared_ptr<Physics::Shape> shape) override;
        PHYSX5_API void RemoveShape(AZStd::shared_ptr<Physics::Shape> shape) override;

        PHYSX5_API void UpdateMassProperties(AzPhysics::MassComputeFlags flags = AzPhysics::MassComputeFlags::DEFAULT,
            const AZ::Vector3& centerOfMassOffsetOverride = AZ::Vector3::CreateZero(),
            const AZ::Matrix3x3& inertiaTensorOverride = AZ::Matrix3x3::CreateIdentity(),
            const float massOverride = 1.0f) override;

    private:
        void CreatePhysXActor(const AzPhysics::RigidBodyConfiguration& configuration);

        void UpdateCenterOfMass(bool includeAllShapesInMassCalculation);
        void SetInertia(const AZ::Matrix3x3& inertia);

        AZStd::shared_ptr<physx::PxRigidDynamic> m_pxRigidActor;
        AZStd::vector<AZStd::shared_ptr<PhysX::Shape>> m_shapes;
        AZStd::string m_name;
        PhysX::ActorData m_actorUserData;
        bool m_startAsleep = false;
    };

    AZ_POP_DISABLE_WARNING
} // namespace PhysX
