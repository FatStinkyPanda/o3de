/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <Multiplayer/MultiplayerUnifiedAPI.h>

#include <AzCore/EBus/Event.h>
#include <AzCore/std/containers/vector.h>
#include <AzCore/std/containers/unordered_map.h>
#include <AzNetworking/DataStructures/TimeoutQueue.h>
#include <Source/NetworkEntity/NetworkEntityTracker.h>
#include <Multiplayer/NetworkEntity/INetworkEntityManager.h>

namespace Multiplayer
{
    class INetworkEntityManager;

    class NetworkEntityAuthorityTracker
    {
    public:
        MULTIPLAYER_UNIFIED_API NetworkEntityAuthorityTracker(INetworkEntityManager& networkEntityManager);

        MULTIPLAYER_UNIFIED_API void SetTimeoutTimeMs(AZ::TimeMs timeoutTimeMs);
        MULTIPLAYER_UNIFIED_API bool DoesEntityHaveOwner(ConstNetworkEntityHandle entityHandle) const;
        MULTIPLAYER_UNIFIED_API bool AddEntityAuthorityManager(ConstNetworkEntityHandle entityHandle, const HostId& newOwner);
        MULTIPLAYER_UNIFIED_API void RemoveEntityAuthorityManager(ConstNetworkEntityHandle entityHandle, const HostId& previousOwner);
        HostId GetEntityAuthorityManager(ConstNetworkEntityHandle entityHandle) const;

    private:
        NetworkEntityAuthorityTracker& operator= (const NetworkEntityAuthorityTracker&) = delete;

        using EntityAuthorityMap = AZStd::unordered_map<NetEntityId, AZStd::vector<HostId>>;

        NetEntityIdSet m_timedOutNetEntityIds;
        EntityAuthorityMap m_entityAuthorityMap;
        INetworkEntityManager& m_networkEntityManager;

        AZ::TimeMs m_timeoutTimeMs = AZ::TimeMs{ 0 };
    };
}
