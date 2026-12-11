/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <Multiplayer/MultiplayerCommonAPI.h>

#include <Multiplayer/NetworkEntity/NetworkEntityHandle.h>
#include <Multiplayer/NetworkInput/IMultiplayerComponentInput.h>
#include <Multiplayer/IMultiplayerDebug.h>
#include <Multiplayer/NetworkTime/INetworkTime.h>
#include <AzCore/RTTI/TypeSafeIntegral.h>

namespace Multiplayer
{
    // Forwards
    class NetBindComponent;

    //! @class NetworkInput
    //! @brief A single networked client input command.
    class NetworkInput final
    {
    public:
        //! Intentionally restrict instancing of these objects to associated containers classes only
        //! This is a mechanism used to restrict calling autonomous client predicted setter functions to the ProcessInput call chain only
        friend class NetworkInputArray;
        friend class NetworkInputMigrationVector;
        friend class NetworkInputHistory;
        friend class NetworkInputChild;

        MULTIPLAYER_COMMON_API NetworkInput(const NetworkInput&);
        MULTIPLAYER_COMMON_API NetworkInput& operator= (const NetworkInput&);

        MULTIPLAYER_COMMON_API void SetClientInputId(ClientInputId inputId);
        MULTIPLAYER_COMMON_API ClientInputId GetClientInputId() const;
        MULTIPLAYER_COMMON_API ClientInputId& ModifyClientInputId();

        MULTIPLAYER_COMMON_API void SetHostFrameId(HostFrameId hostFrameId);
        MULTIPLAYER_COMMON_API HostFrameId GetHostFrameId() const;
        MULTIPLAYER_COMMON_API HostFrameId& ModifyHostFrameId();

        MULTIPLAYER_COMMON_API void SetHostTimeMs(AZ::TimeMs hostTimeMs);
        MULTIPLAYER_COMMON_API AZ::TimeMs GetHostTimeMs() const;
        MULTIPLAYER_COMMON_API AZ::TimeMs& ModifyHostTimeMs();

        MULTIPLAYER_COMMON_API void SetHostBlendFactor(float hostBlendFactor);
        MULTIPLAYER_COMMON_API float GetHostBlendFactor() const;

        void AttachNetBindComponent(NetBindComponent* netBindComponent);

        bool Serialize(AzNetworking::ISerializer& serializer);

        //! Fetches a vector of datums detailing which values per component input were
        //! not the default
        //! @return A vector of datums detailing inputs and their non-default values
        MULTIPLAYER_COMMON_API AZStd::vector<MultiplayerAuditingElement> GetComponentInputDeltaLogs() const;

        //! Returns the name of the owner entity of this input
        //! @return An AZStd::string of the owning entity's name
        MULTIPLAYER_COMMON_API const AZStd::string GetOwnerName() const;

        MULTIPLAYER_COMMON_API const IMultiplayerComponentInput* FindComponentInput(NetComponentId componentId) const;
        MULTIPLAYER_COMMON_API IMultiplayerComponentInput* FindComponentInput(NetComponentId componentId);

        template <class InputType>
        const InputType* FindComponentInput() const
        {
            return static_cast<const InputType*>(FindComponentInput(InputType::s_netComponentId));
        }

        template <typename InputType>
        InputType* FindComponentInput()
        {
            return static_cast<InputType*>(FindComponentInput(InputType::s_netComponentId));
        }

    private:
        //! Only associated containers can instance; see above comments.
        NetworkInput() = default;
        void CopyInternal(const NetworkInput& rhs);

        MultiplayerComponentInputVector m_componentInputs;
        ClientInputId m_inputId = ClientInputId{ 0 };
        HostFrameId m_hostFrameId = InvalidHostFrameId;
        AZ::TimeMs m_hostTimeMs = AZ::Time::ZeroTimeMs;
        float m_hostBlendFactor = 0.f;
        ConstNetworkEntityHandle m_owner;
        bool m_wasAttached = false;
    };
}
