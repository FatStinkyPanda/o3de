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
#include "TubeShape.h"

namespace LmbrCentral
{
    /// Provide a Component interface for TubeShape functionality.
    class TubeShapeComponent
        : public AZ::Component
    {
    public:
        AZ_COMPONENT(TubeShapeComponent, TubeShapeComponentTypeId);
        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

        TubeShapeComponent() = default;
        LMBRCENTRAL_API explicit TubeShapeComponent(const TubeShape& tubeShape);

        // AZ::Component
        LMBRCENTRAL_API void Activate() override;
        LMBRCENTRAL_API void Deactivate() override;

    private:
        LMBRCENTRAL_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        LMBRCENTRAL_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
        LMBRCENTRAL_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);

        TubeShape m_tubeShape;
    };

    /// Concrete EntityDebugDisplay implementation for TubeShape.
    class TubeShapeDebugDisplayComponent
        : public EntityDebugDisplayComponent
        , public ShapeComponentNotificationsBus::Handler
    {
    public:
        AZ_COMPONENT(TubeShapeDebugDisplayComponent, "{FC8D0C5A-FEED-4C79-A4C6-E18A966EE8CE}", EntityDebugDisplayComponent)
        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

        TubeShapeDebugDisplayComponent() = default;
        explicit TubeShapeDebugDisplayComponent(const TubeShapeMeshConfig& tubeShapeMeshConfig)
            : m_tubeShapeMeshConfig(tubeShapeMeshConfig) {}

        // AZ::Component
        LMBRCENTRAL_API void Activate() override;
        LMBRCENTRAL_API void Deactivate() override;

        // EntityDebugDisplayComponent
        LMBRCENTRAL_API void Draw(AzFramework::DebugDisplayRequests& debugDisplay) override;

    private:
        AZ_DISABLE_COPY_MOVE(TubeShapeDebugDisplayComponent)

        // ShapeComponentNotificationsBus
        LMBRCENTRAL_API void OnShapeChanged(ShapeChangeReasons changeReason) override;

        void GenerateVertices();

        ShapeMesh m_tubeShapeMesh; ///< Buffer to hold index and vertex data for the TubeShape when drawing.
        TubeShapeMeshConfig m_tubeShapeMeshConfig; ///< Configuration to control how the TubeShape should look.
        AZ::SplinePtr m_spline = nullptr; ///< Reference to the Spline.
        SplineAttribute<float> m_radiusAttribute; ///< Radius Attribute.
        float m_radius = 0.0f; ///< Global radius for the Tube.
    };
} // namespace LmbrCentral
