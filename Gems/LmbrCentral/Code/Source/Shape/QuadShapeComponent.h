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
#include "QuadShape.h"

namespace LmbrCentral
{
    //! Provide a Component interface for QuadShape functionality.
    class QuadShapeComponent
        : public AZ::Component
    {
    public:
        AZ_COMPONENT(LmbrCentral::QuadShapeComponent, QuadShapeComponentTypeId);
        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

        //! AZ::Component overrides...
        LMBRCENTRAL_API void Activate() override;
        LMBRCENTRAL_API void Deactivate() override;
        LMBRCENTRAL_API bool ReadInConfig(const AZ::ComponentConfig* baseConfig) override;
        LMBRCENTRAL_API bool WriteOutConfig(AZ::ComponentConfig* outBaseConfig) const override;

    private:
        LMBRCENTRAL_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        LMBRCENTRAL_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
        LMBRCENTRAL_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
        LMBRCENTRAL_API static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);

        QuadShape m_quadShape; ///< Stores underlying quad type for this component.
    };

    //! Concrete EntityDebugDisplay implementation for QuadShape.
    class QuadShapeDebugDisplayComponent
        : public EntityDebugDisplayComponent
        , public ShapeComponentNotificationsBus::Handler
    {
    public:
        AZ_COMPONENT(LmbrCentral::QuadShapeDebugDisplayComponent, "{77B1AD7C-445C-46C1-8A90-6F86F307B7CD}", EntityDebugDisplayComponent);
        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

        QuadShapeDebugDisplayComponent() = default;

        //! AZ::Component Overrides...
        LMBRCENTRAL_API void Activate() override;
        LMBRCENTRAL_API void Deactivate() override;
        LMBRCENTRAL_API bool ReadInConfig(const AZ::ComponentConfig* baseConfig) override;
        LMBRCENTRAL_API bool WriteOutConfig(AZ::ComponentConfig* outBaseConfig) const override;

        //! EntityDebugDisplayComponent Overrides...
        LMBRCENTRAL_API void Draw(AzFramework::DebugDisplayRequests& debugDisplay) override;

    private:
        AZ_DISABLE_COPY_MOVE(QuadShapeDebugDisplayComponent);

        // ShapeComponentNotificationsBus
        LMBRCENTRAL_API void OnShapeChanged(ShapeChangeReasons changeReason) override;

        QuadShapeConfig m_quadShapeConfig; ///< Stores configuration data for quad shape.
        AZ::Vector3 m_nonUniformScale = AZ::Vector3::CreateOne(); ///< Caches non-uniform scale for this entity.
    };
} // namespace LmbrCentral
