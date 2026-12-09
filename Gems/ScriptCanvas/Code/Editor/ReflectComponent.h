/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <ScriptCanvas/ScriptCanvasEditorAPI.h>

#include <AzCore/Component/Component.h>

namespace ScriptCanvasEditor
{
    /*!
    System Component for managing the class reflections of Editor introduced types
    */
    class ReflectComponent
        : public AZ::Component
    {
    public:
        AZ_COMPONENT(ReflectComponent, "{5F1D37D8-A72A-4C38-B7E7-6BBC90272F92}");

        ReflectComponent() = default;

        SCRIPTCANVAS_EDITOR_API static void Reflect(AZ::ReflectContext* context);

        SCRIPTCANVAS_EDITOR_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        SCRIPTCANVAS_EDITOR_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
        SCRIPTCANVAS_EDITOR_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);

        //// AZ::Component
        SCRIPTCANVAS_EDITOR_API void Activate();
        SCRIPTCANVAS_EDITOR_API void Deactivate();
        ////

        void ReflectEventTypes();
    };
}
