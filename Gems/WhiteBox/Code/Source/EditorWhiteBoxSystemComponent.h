/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <WhiteBox/WhiteBoxEditorAPI.h>

#include "WhiteBoxSystemComponent.h"
#include <AzToolsFramework/ActionManager/ActionManagerRegistrationNotificationBus.h>

namespace WhiteBox
{
    //! System component for the White Box Editor/Tool application.
    class EditorWhiteBoxSystemComponent
        : public WhiteBoxSystemComponent
        , public AzToolsFramework::ActionManagerRegistrationNotificationBus::Handler
    {
    public:
        AZ_COMPONENT(EditorWhiteBoxSystemComponent, "{42D40E84-A8C4-474B-A4D6-B665CCEA8A83}", WhiteBoxSystemComponent);
        WHITEBOX_EDITOR_API static void Reflect(AZ::ReflectContext* context);

        // ActionManagerRegistrationNotificationBus overrides ...
        WHITEBOX_EDITOR_API void OnActionContextModeRegistrationHook() override;
        WHITEBOX_EDITOR_API void OnActionUpdaterRegistrationHook() override;
        WHITEBOX_EDITOR_API void OnActionRegistrationHook() override;
        WHITEBOX_EDITOR_API void OnActionContextModeBindingHook() override;
        WHITEBOX_EDITOR_API void OnMenuBindingHook() override;

    private:
        // AZ::Component ...
        WHITEBOX_EDITOR_API void Activate() override;
        WHITEBOX_EDITOR_API void Deactivate() override;

        WHITEBOX_EDITOR_API static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);
    };
} // namespace WhiteBox
