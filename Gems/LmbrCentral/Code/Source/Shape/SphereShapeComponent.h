/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <LmbrCentral/LmbrCentralAPI.h>

#include <AzCore/Component/Component.h>
#include "Rendering/EntityDebugDisplayComponent.h"
#include "SphereShape.h"

namespace LmbrCentral
{
    /// Provide a Component interface for SphereShape functionality.
    class SphereShapeComponent
        : public AZ::Component
    {
    public:
        AZ_COMPONENT(SphereShapeComponent, SphereShapeComponentTypeId);
        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

        // AZ::Component
        LMBRCENTRAL_API void Activate() override;
        LMBRCENTRAL_API void Deactivate() override;
        LMBRCENTRAL_API bool ReadInConfig(const AZ::ComponentConfig* baseConfig) override;
        LMBRCENTRAL_API bool WriteOutConfig(AZ::ComponentConfig* outBaseConfig) const override;

    private:
        LMBRCENTRAL_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        LMBRCENTRAL_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
        LMBRCENTRAL_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);

        SphereShape m_sphereShape; ///< Stores underlying sphere type for this component.
    };

    /// Concrete EntityDebugDisplay implementation for SphereShape.
    class SphereShapeDebugDisplayComponent
        : public EntityDebugDisplayComponent
        , public ShapeComponentNotificationsBus::Handler
    {
    public:
        AZ_COMPONENT(SphereShapeDebugDisplayComponent, "{C3E8DEF0-3786-4765-8B19-BDCB5E966980}", EntityDebugDisplayComponent)
        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

        SphereShapeDebugDisplayComponent() = default;

        // AZ::Component
        LMBRCENTRAL_API void Activate() override;
        LMBRCENTRAL_API void Deactivate() override;
        LMBRCENTRAL_API bool ReadInConfig(const AZ::ComponentConfig* baseConfig) override;
        LMBRCENTRAL_API bool WriteOutConfig(AZ::ComponentConfig* outBaseConfig) const override;

        // EntityDebugDisplayComponent
        LMBRCENTRAL_API void Draw(AzFramework::DebugDisplayRequests& debugDisplay) override;

    private:
        AZ_DISABLE_COPY_MOVE(SphereShapeDebugDisplayComponent)

        // ShapeComponentNotificationsBus
        LMBRCENTRAL_API void OnShapeChanged(ShapeChangeReasons changeReason) override;

        SphereShapeConfig m_sphereShapeConfig; ///< Stores configuration data for sphere shape.
    };
} // namespace LmbrCentral
