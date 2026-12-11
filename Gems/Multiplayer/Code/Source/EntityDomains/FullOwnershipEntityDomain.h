/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <Multiplayer/MultiplayerCommonAPI.h>

#include <Multiplayer/EntityDomains/IEntityDomain.h>

namespace Multiplayer 
{
    class FullOwnershipEntityDomain
        : public IEntityDomain
    {
    public:
        FullOwnershipEntityDomain() = default;
        FullOwnershipEntityDomain(const FullOwnershipEntityDomain& rhs) = default;

        //! IEntityDomain overrides.
        //! @{
        MULTIPLAYER_COMMON_API void SetAabb(const AZ::Aabb& aabb) override;
        MULTIPLAYER_COMMON_API const AZ::Aabb& GetAabb() const override;
        MULTIPLAYER_COMMON_API bool IsInDomain(const ConstNetworkEntityHandle& entityHandle) const override;
        MULTIPLAYER_COMMON_API void HandleLossOfAuthoritativeReplicator(const ConstNetworkEntityHandle& entityHandle) override;
        MULTIPLAYER_COMMON_API void DebugDraw() const override;
        //! @}
    };
}
