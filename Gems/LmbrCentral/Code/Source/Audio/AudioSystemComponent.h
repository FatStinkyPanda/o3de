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

#include <LmbrCentral/Audio/AudioSystemComponentBus.h>
#include <AzFramework/API/ApplicationAPI.h>

namespace LmbrCentral
{
    /*!
     * AudioSystemComponent
     * Handles requests of a global context for the audio system.
     * The requests are not tied to an AZ::Entity.
     */
    class AudioSystemComponent
        : public AZ::Component
        , protected AudioSystemComponentRequestBus::Handler
        , protected AzFramework::LevelSystemLifecycleNotificationBus::Handler
    {
    public:
        AZ_COMPONENT(AudioSystemComponent, "{666E28D2-FC99-4D41-861D-3758C5070653}");

        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

        LMBRCENTRAL_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        LMBRCENTRAL_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);

        AudioSystemComponent() = default;
        ~AudioSystemComponent() override = default;

    protected:

        ////////////////////////////////////////////////////////////////////////
        // AZ::Component interface implementation
        LMBRCENTRAL_API void Init() override;
        LMBRCENTRAL_API void Activate() override;
        LMBRCENTRAL_API void Deactivate() override;
        ////////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // AudioSystemComponentRequestBus::Handler interface implementation
        LMBRCENTRAL_API bool IsAudioSystemInitialized() override;
        LMBRCENTRAL_API void GlobalStopAllSounds() override;
        LMBRCENTRAL_API void GlobalMuteAudio() override;
        LMBRCENTRAL_API void GlobalUnmuteAudio() override;
        LMBRCENTRAL_API void GlobalRefreshAudio(AZStd::string_view levelName) override;
        LMBRCENTRAL_API void GlobalExecuteAudioTrigger(const char* triggerName, AZ::EntityId callbackOwnerEntityId) override;
        LMBRCENTRAL_API void GlobalKillAudioTrigger(const char* triggerName, AZ::EntityId callbackOwnerEntityId) override;
        LMBRCENTRAL_API void GlobalSetAudioRtpc(const char* rtpcName, float value) override;
        LMBRCENTRAL_API void GlobalResetAudioRtpcs() override;
        LMBRCENTRAL_API void GlobalSetAudioSwitchState(const char* switchName, const char* stateName) override;
        LMBRCENTRAL_API void LevelLoadAudio(AZStd::string_view levelName) override;
        LMBRCENTRAL_API void LevelUnloadAudio() override;

        ////////////////////////////////////////////////////////////////////////
        // AzFramework::LevelSystemLifecycleNotificationBus::Handler implementation
        LMBRCENTRAL_API void OnLoadingStart(const char* levelName) override;
        LMBRCENTRAL_API void OnUnloadComplete(const char* levelName) override;
    };

} // namespace LmbrCentral
