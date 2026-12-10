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
#include "BoxShape.h"

namespace LmbrCentral
{
    /// Provide a Component interface for BoxShape functionality.
    class BoxShapeComponent
        : public AZ::Component
    {
    public:
        AZ_COMPONENT(BoxShapeComponent, BoxShapeComponentTypeId)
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
        LMBRCENTRAL_API static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);

        BoxShape m_boxShape; ///< Stores underlying box type for this component.
    };

    /// Concrete EntityDebugDisplay implementation for BoxShape.
    class BoxShapeDebugDisplayComponent
        : public EntityDebugDisplayComponent
        , public ShapeComponentNotificationsBus::Handler
    {
    public:
        AZ_COMPONENT(BoxShapeDebugDisplayComponent, "{2B0F198B-6753-4191-A024-2AFE0E228D93}", EntityDebugDisplayComponent)
        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

        BoxShapeDebugDisplayComponent() = default;

        // AZ::Component
        LMBRCENTRAL_API void Activate() override;
        LMBRCENTRAL_API void Deactivate() override;
        LMBRCENTRAL_API bool ReadInConfig(const AZ::ComponentConfig* baseConfig) override;
        LMBRCENTRAL_API bool WriteOutConfig(AZ::ComponentConfig* outBaseConfig) const override;

        // EntityDebugDisplayComponent
        LMBRCENTRAL_API void Draw(AzFramework::DebugDisplayRequests& debugDisplay) override;

    private:
        AZ_DISABLE_COPY_MOVE(BoxShapeDebugDisplayComponent)

        // ShapeComponentNotificationsBus
        LMBRCENTRAL_API void OnShapeChanged(ShapeChangeReasons changeReason) override;

        BoxShapeConfig m_boxShapeConfig; ///< Stores configuration data for box shape.
        AZ::Vector3 m_nonUniformScale = AZ::Vector3::CreateOne(); ///< Caches non-uniform scale for this entity.
    };
} // namespace LmbrCentral
