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
#include "AxisAlignedBoxShape.h"

namespace LmbrCentral
{
    /// Provide a Component interface for AxisAlignedBoxShape functionality.
    class AxisAlignedBoxShapeComponent
        : public AZ::Component
    {
    public:
        AZ_COMPONENT(AxisAlignedBoxShapeComponent, AxisAlignedBoxShapeComponentTypeId)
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

        AxisAlignedBoxShape m_aaboxShape; ///< Stores underlying box type for this component.
    };

    /// Concrete EntityDebugDisplay implementation for BoxShape.
    class AxisAlignedBoxShapeDebugDisplayComponent
        : public EntityDebugDisplayComponent
        , public ShapeComponentNotificationsBus::Handler
    {
    public:
        AZ_COMPONENT(AxisAlignedBoxShapeDebugDisplayComponent, "{BA93F933-1DC9-4E0E-B930-A7E3968D5DD1}", EntityDebugDisplayComponent)
        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

        AxisAlignedBoxShapeDebugDisplayComponent() = default;

        // AZ::Component
        LMBRCENTRAL_API void Activate() override;
        LMBRCENTRAL_API void Deactivate() override;
        LMBRCENTRAL_API bool ReadInConfig(const AZ::ComponentConfig* baseConfig) override;
        LMBRCENTRAL_API bool WriteOutConfig(AZ::ComponentConfig* outBaseConfig) const override;

        // EntityDebugDisplayComponent
        LMBRCENTRAL_API void Draw(AzFramework::DebugDisplayRequests& debugDisplay) override;

    private:
        AZ_DISABLE_COPY_MOVE(AxisAlignedBoxShapeDebugDisplayComponent)

        // ShapeComponentNotificationsBus
        LMBRCENTRAL_API void OnShapeChanged(ShapeChangeReasons changeReason) override;

        BoxShapeConfig m_boxShapeConfig; ///< Stores configuration data for box shape.
    };
} // namespace LmbrCentral
