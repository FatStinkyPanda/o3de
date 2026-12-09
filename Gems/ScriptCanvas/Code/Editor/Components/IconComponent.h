/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <ScriptCanvas/ScriptCanvasEditorAPI.h>

#include <AzCore/Math/Uuid.h>
#include <AzCore/Component/Component.h>
#include <Editor/Include/ScriptCanvas/Bus/IconBus.h>

namespace ScriptCanvasEditor
{
    class IconComponent
        : public AZ::Component
        , public IconBus::Handler
    {
    public:
        AZ_COMPONENT(IconComponent, "{242FEF0E-1E3D-4F49-877F-F83E6B70F138}");
        static AZStd::string LookupClassIcon(const AZ::Uuid& classId);

        IconComponent() = default;
        IconComponent(const AZ::Uuid& classId);
        ~IconComponent() = default;

        SCRIPTCANVAS_EDITOR_API static void Reflect(AZ::ReflectContext* serialize);

        // AZ::Component
        SCRIPTCANVAS_EDITOR_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        SCRIPTCANVAS_EDITOR_API static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);
        SCRIPTCANVAS_EDITOR_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
        SCRIPTCANVAS_EDITOR_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);

        SCRIPTCANVAS_EDITOR_API void Init() override;
        SCRIPTCANVAS_EDITOR_API void Activate() override;
        SCRIPTCANVAS_EDITOR_API void Deactivate() override;

        // IconBus
        SCRIPTCANVAS_EDITOR_API AZStd::string GetIconPath() const override;

    private:
        AZStd::string m_iconPath;
    };
}
