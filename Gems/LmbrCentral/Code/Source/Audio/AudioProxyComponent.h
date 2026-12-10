/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <LmbrCentral/LmbrCentralAPI.h>

#include <AzCore/std/containers/map.h>
#include <AzCore/Math/Transform.h>

#include <AzCore/Component/Component.h>
#include <AzCore/Component/TransformBus.h>
#include <LmbrCentral/Audio/AudioProxyComponentBus.h>

namespace LmbrCentral
{
    /*!
     * AudioProxyComponent
     *  A component wrapper for an AudioProxy,
     *  which acts as a proxy for a logical Audio Object.
     *  ATL components 'share' the AudioProxyComponent on an Entity.
     *  There is only 1 AudioProxyComponent allowed on an Entity.
     */
    class AudioProxyComponent
        : public AZ::Component
        , public AZ::TransformNotificationBus::Handler
        , public AudioProxyComponentRequestBus::Handler
    {
    public:
        /*!
         * AZ::Component
         */
        AZ_COMPONENT(AudioProxyComponent, "{0EE6EE0F-7939-4AB8-B0E3-F9B3925D61EE}");
        LMBRCENTRAL_API void Activate() override;
        LMBRCENTRAL_API void Deactivate() override;

        /*!
         * AZ::TransformNotificationBus::Handler
         * Required Interface
         */
        LMBRCENTRAL_API void OnTransformChanged(const AZ::Transform&, const AZ::Transform&) override;


        /*!
         * AudioProxyComponentRequestBus::Handler
         * Required Interface
         */
        LMBRCENTRAL_API bool ExecuteTrigger(
            const Audio::TAudioControlID triggerID
        ) override;

        LMBRCENTRAL_API bool ExecuteSourceTrigger(
            const Audio::TAudioControlID triggerID,
            const Audio::SAudioSourceInfo& sourceInfo
        ) override;

        LMBRCENTRAL_API void KillTrigger(const Audio::TAudioControlID triggerID) override;
        LMBRCENTRAL_API void KillAllTriggers() override;

        LMBRCENTRAL_API void SetRtpcValue(const Audio::TAudioControlID rtpcID, float value) override;
        LMBRCENTRAL_API void SetSwitchState(const Audio::TAudioControlID switchID, const Audio::TAudioSwitchStateID stateID) override;
        LMBRCENTRAL_API void SetEnvironmentAmount(const Audio::TAudioEnvironmentID environmentID, float amount) override;
        void SetMovesWithEntity(bool shouldTrackEntity) override
        {
            m_tracksEntityPosition = shouldTrackEntity;
        }
        LMBRCENTRAL_API void SetObstructionCalcType(const Audio::ObstructionType type) override;
        LMBRCENTRAL_API void SetPosition(const Audio::SATLWorldPosition& position) override;
        LMBRCENTRAL_API void SetMultiplePositions(const Audio::MultiPositionParams& params) override;

    protected:
        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided)
        {
            provided.push_back(AZ_CRC_CE("AudioProxyService"));
        }

        static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required)
        {
            required.push_back(AZ_CRC_CE("TransformService"));
        }

        static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible)
        {
            incompatible.push_back(AZ_CRC_CE("AudioProxyService"));
        }

        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);

    private:
        //! Transient data
        Audio::IAudioProxy* m_audioProxy = nullptr;
        bool m_tracksEntityPosition = true;
        AZ::Transform m_transform;

        //! Serialized data
        // None!  The AudioProxyComponent, by design, is completely transient.
    };

} // namespace LmbrCentral
