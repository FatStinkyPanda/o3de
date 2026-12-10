/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AtomLyIntegration/CommonFeatures/CommonFeaturesAtomAPI.h>

#include <Atom/RPI.Public/SceneBus.h>
#include <AtomLyIntegration/CommonFeatures/Grid/GridComponentBus.h>
#include <AtomLyIntegration/CommonFeatures/Grid/GridComponentConfig.h>
#include <AzCore/Component/Component.h>
#include <AzCore/Component/TransformBus.h>

namespace AZ
{
    namespace Render
    {
        //! Controls behavior and rendering of a wireframe grid
        class GridComponentController final
            : public GridComponentRequestBus::Handler
            , public AZ::TransformNotificationBus::Handler
            , public AZ::RPI::SceneNotificationBus::Handler
        {
        public:
            friend class EditorGridComponent;

            AZ_CLASS_ALLOCATOR(GridComponentController, SystemAllocator);
            AZ_RTTI(AZ::Render::GridComponentController, "{D2FF04F5-2F8D-44C5-99CA-A6FF800187DD}");

            static void Reflect(ReflectContext* context);
            COMMONFEATURESATOM_API static void GetProvidedServices(ComponentDescriptor::DependencyArrayType& provided);
            COMMONFEATURESATOM_API static void GetIncompatibleServices(ComponentDescriptor::DependencyArrayType& incompatible);

            GridComponentController() = default;
            COMMONFEATURESATOM_API GridComponentController(const GridComponentConfig& config);

            COMMONFEATURESATOM_API void Activate(EntityId entityId);
            COMMONFEATURESATOM_API void Deactivate();
            COMMONFEATURESATOM_API void SetConfiguration(const GridComponentConfig& config);
            COMMONFEATURESATOM_API const GridComponentConfig& GetConfiguration() const;

            static constexpr float MinGridSize = 0.0f;
            static constexpr float MaxGridSize = 1000000.0f;
            static constexpr float MinSpacing = 0.01f;

        private:
            AZ_DISABLE_COPY(GridComponentController);

            //! GridComponentRequestBus overrides...
            COMMONFEATURESATOM_API void SetSize(float size) override;
            COMMONFEATURESATOM_API float GetSize() const override;
            COMMONFEATURESATOM_API void SetPrimarySpacing(float spacing) override;
            COMMONFEATURESATOM_API float GetPrimarySpacing() const override;
            COMMONFEATURESATOM_API void SetSecondarySpacing(float spacing) override;
            COMMONFEATURESATOM_API float GetSecondarySpacing() const override;

            COMMONFEATURESATOM_API void SetAxisColor(const AZ::Color& color) override;
            COMMONFEATURESATOM_API AZ::Color GetAxisColor() const override;
            COMMONFEATURESATOM_API void SetPrimaryColor(const AZ::Color& color) override;
            COMMONFEATURESATOM_API AZ::Color GetPrimaryColor() const override;
            COMMONFEATURESATOM_API void SetSecondaryColor(const AZ::Color& color) override;
            COMMONFEATURESATOM_API AZ::Color GetSecondaryColor() const override;

            //! AZ::TransformNotificationBus::Handler overrides ...
            COMMONFEATURESATOM_API void OnTransformChanged(const Transform& local, const Transform& world) override;

            // AZ::RPI::SceneNotificationBus::Handler overrides ...
            COMMONFEATURESATOM_API void OnBeginPrepareRender() override;

            void BuildGrid();

            EntityId m_entityId;
            GridComponentConfig m_configuration;
            AZStd::vector<AZ::Vector3> m_axisGridPoints;
            AZStd::vector<AZ::Vector3> m_primaryGridPoints;
            AZStd::vector<AZ::Vector3> m_secondaryGridPoints;
            bool m_dirty = true; // must be set to true for any configuration change that rebuilds the grid
        };
    } // namespace Render
} // namespace AZ
