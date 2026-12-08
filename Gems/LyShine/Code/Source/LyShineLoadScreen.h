/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <LyShine/LyShineAPI.h>

#include <LoadScreenBus.h>

#if AZ_LOADSCREENCOMPONENT_ENABLED

#include <AzCore/Component/Component.h>

namespace LyShine
{
    class LyShineLoadScreenComponent
        : public AZ::Component
        , public LoadScreenNotificationBus::Handler
        , public LoadScreenUpdateNotificationBus::Handler
    {
    public:
        AZ_COMPONENT(LyShineLoadScreenComponent, "{AE8DA868-1069-48FF-8ED7-AC28829366BB}");

        LYSHINE_API static void Reflect(AZ::ReflectContext* context);
        LYSHINE_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        LYSHINE_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);

    public:
        LyShineLoadScreenComponent() = default;
        ~LyShineLoadScreenComponent() = default;

        // AZ::Component
        LYSHINE_API void Init() override;
        LYSHINE_API void Activate() override;
        LYSHINE_API void Deactivate() override;
        // ~AZ::Component

        // LoadScreenNotificationBus::Handler
        LYSHINE_API bool NotifyGameLoadStart(bool usingLoadingThread) override;
        LYSHINE_API bool NotifyLevelLoadStart(bool usingLoadingThread) override;
        LYSHINE_API void NotifyLoadEnd() override;
        // ~LoadScreenNotificationBus::Handler

        // LoadScreenUpdateNotificationBus::Handler
        LYSHINE_API void UpdateAndRender(float deltaTimeInSeconds) override;
        LYSHINE_API void LoadThreadUpdate(float deltaTimeInSeconds) override;
        LYSHINE_API void LoadThreadRender() override;
        // ~LoadScreenUpdateNotificationBus::Handler

    protected:
        void Reset();
        AZ::EntityId loadFromCfg(const char* pathVarName, const char* autoPlayVarName);

        bool m_isPlaying{ false };

        AZ::EntityId m_gameCanvasEntityId{};
        AZ::EntityId m_levelCanvasEntityId{};
    };
} // namespace LyShine

#endif // AZ_LOADSCREENCOMPONENT_ENABLED
