/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <GradientSignal/Editor/GradientSignalEditorAPI.h>

#include <GradientSignal/Components/GradientTransformComponent.h>
#include <LmbrCentral/Component/EditorWrappedComponentBase.h>

namespace GradientSignal
{
    class EditorGradientTransformComponent
        : public LmbrCentral::EditorWrappedComponentBase<GradientTransformComponent, GradientTransformConfig>
        , private LmbrCentral::DependencyNotificationBus::Handler
    {
    public:
        using BaseClassType = LmbrCentral::EditorWrappedComponentBase<GradientTransformComponent, GradientTransformConfig>;
        AZ_EDITOR_COMPONENT(EditorGradientTransformComponent, "{33B2AEB0-DD12-44E8-AAF0-5B227D3703FF}", BaseClassType);
        GRADIENTSIGNAL_EDITOR_API static void Reflect(AZ::ReflectContext* context);

        // AZ::Component interface
        GRADIENTSIGNAL_EDITOR_API void Activate() override;
        GRADIENTSIGNAL_EDITOR_API void Deactivate() override;

        //////////////////////////////////////////////////////////////////////////
        // DependencyNotificationBus
        GRADIENTSIGNAL_EDITOR_API void OnCompositionChanged() override;

        static constexpr const char* const s_categoryName = "Gradient Modifiers";
        static constexpr const char* const s_componentName = "Gradient Transform Modifier";
        static constexpr const char* const s_componentDescription = "Transforms coordinates into a space relative to a shape, allowing other transform and sampling modifications";
        static constexpr const char* const s_icon = "Editor/Icons/Components/GradientModifier.svg";
        static constexpr const char* const s_viewportIcon = "Editor/Icons/Components/Viewport/GradientModifier.svg";
        static constexpr const char* const s_helpUrl = "https://www.o3de.org/docs/user-guide/components/reference/gradient-modifiers/gradient-transform-modifier/";

    private:
        GRADIENTSIGNAL_EDITOR_API AZ::u32 ConfigurationChanged() override;

        void UpdateFromShape();
    };
} //namespace GradientSignal
