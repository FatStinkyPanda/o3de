/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AtomLyIntegration/CommonFeatures/CommonFeaturesAtomEditorAPI.h>

#include <AzCore/PlatformDef.h>
#include <AzFramework/Entity/EntityDebugDisplayBus.h>
#include <AzFramework/Visibility/BoundsBus.h>

#include <Atom/Feature/Utils/EditorRenderComponentAdapter.h>
#include <CoreLights/AreaLightComponent.h>

namespace AZ
{
    namespace Render
    {
        class EditorAreaLightComponent final
            : public EditorRenderComponentAdapter<AreaLightComponentController, AreaLightComponent, AreaLightComponentConfig>
            , private AzFramework::EntityDebugDisplayEventBus::Handler
            , public AzFramework::BoundsRequestBus::Handler
        {
        public:
            using BaseClass = EditorRenderComponentAdapter<AreaLightComponentController, AreaLightComponent, AreaLightComponentConfig>;
            AZ_EDITOR_COMPONENT(AZ::Render::EditorAreaLightComponent, EditorAreaLightComponentTypeId, BaseClass);

            COMMONFEATURESATOM_EDITOR_API static void Reflect(AZ::ReflectContext* context);

            EditorAreaLightComponent() = default;
            COMMONFEATURESATOM_EDITOR_API EditorAreaLightComponent(const AreaLightComponentConfig& config);

            COMMONFEATURESATOM_EDITOR_API void Activate() override;
            COMMONFEATURESATOM_EDITOR_API void Deactivate() override;

            // BoundsRequestBus overrides ...
            COMMONFEATURESATOM_EDITOR_API AZ::Aabb GetWorldBounds() const override;
            COMMONFEATURESATOM_EDITOR_API AZ::Aabb GetLocalBounds() const override;

        private:
            // AzFramework::EntityDebugDisplayEventBus::Handler overrides...
            COMMONFEATURESATOM_EDITOR_API void DisplayEntityViewport(
                const AzFramework::ViewportInfo& viewportInfo,
                AzFramework::DebugDisplayRequests& debugDisplay) override;

            // AzToolsFramework::EditorEntityVisibilityNotificationBus::Handler overrides (inherited from EditorRenderComponentAdapter)
            COMMONFEATURESATOM_EDITOR_API void OnEntityVisibilityChanged(bool visibility) override;

            // EditorRenderComponentAdapter overrides...
            COMMONFEATURESATOM_EDITOR_API bool ShouldActivateController() const override;

            bool HandleLightTypeChange();

            COMMONFEATURESATOM_EDITOR_API u32 OnConfigurationChanged() override;

            AreaLightComponentConfig::LightType m_lightType {AreaLightComponentConfig::LightType::Unknown}; // Used to detect when the configuration's light type changes.
        };

    } // namespace Render
} // namespace AZ
