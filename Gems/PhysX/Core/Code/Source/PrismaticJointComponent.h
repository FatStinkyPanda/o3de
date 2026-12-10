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
#include <PhysX/Joint/PhysXJointRequestsBus.h>
#include <Source/JointComponent.h>

namespace PhysX
{
    //! Provides runtime support for prismatic joints.
    //! Prismatic joints allow no rotation, but allow sliding along a direction aligned with the x-axis of both bodies'
    //! joint frames.
    class PrismaticJointComponent
        : public JointComponent
        , protected JointRequestBus::Handler
    {
    public:
        AZ_COMPONENT(PrismaticJointComponent, "{9B34CA1B-C063-4D42-A15B-CE6CD7C828DC}", JointComponent);

        PHYSX5_API static void Reflect(AZ::ReflectContext* context);

        PrismaticJointComponent() = default;
        PHYSX5_API PrismaticJointComponent(
            const JointComponentConfiguration& configuration,
            const JointGenericProperties& genericProperties,
            const JointLimitProperties& limitProperties,
            const JointMotorProperties& motorProperties);
        ~PrismaticJointComponent() = default;

    protected:
        // JointComponent overrides ...
        PHYSX5_API void InitNativeJoint() override;
        PHYSX5_API void DeinitNativeJoint() override;

        // JointRequestBus::Handler overrides ...
        PHYSX5_API float GetPosition() const override;
        PHYSX5_API float GetVelocity() const override;
        PHYSX5_API AZ::Transform GetTransform() const override;
        PHYSX5_API void SetVelocity(float velocity) override;
        PHYSX5_API void SetMaximumForce(float force) override;
        PHYSX5_API AZStd::pair<float, float> GetLimits() const override;

    private:
        bool TryCachePhysXD6Joint();

        physx::PxJoint* m_nativeJoint{ nullptr };
        // D6 joint will only be used when the "Use Motor" option is enabled.
        physx::PxD6Joint* m_nativeD6Joint{ nullptr };
    };
} // namespace PhysX
