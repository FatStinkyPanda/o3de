/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <Multiplayer/MultiplayerCommonAPI.h>

#include <AzNetworking/Serialization/ISerializer.h>
#include <AzNetworking/DataStructures/ByteBuffer.h>
#include <Multiplayer/MultiplayerTypes.h>

namespace Multiplayer
{
    struct IRpcParamStruct;

    //! @class NetworkEntityRpcMessage
    //! @brief Remote procedure call data.
    class NetworkEntityRpcMessage
    {
    public:
        AZ_TYPE_INFO(NetworkEntityRpcMessage, "{3AA5E1A5-6383-46C1-9817-F1B8C2325178}");

        NetworkEntityRpcMessage() = default;
        MULTIPLAYER_COMMON_API NetworkEntityRpcMessage(NetworkEntityRpcMessage&& rhs);
        MULTIPLAYER_COMMON_API NetworkEntityRpcMessage(const NetworkEntityRpcMessage& rhs);

        //! Fill explicit constructor.
        //! @param rpcDeliveryType the delivery type (origin and target) for this rpc
        //! @param entityId        the networked entityId of the entity handling this rpc
        //! @param componentType   the networked componentId of the component handling this rpc
        //! @param rpcIndex        the component defined rpc index, so the component knows which rpc this message corresponds to
        //! @param isReliable      whether or not this rpc should be sent reliably
        MULTIPLAYER_COMMON_API explicit NetworkEntityRpcMessage(RpcDeliveryType rpcDeliveryType, NetEntityId entityId, NetComponentId componentId, RpcIndex rpcIndex, ReliabilityType isReliable);

        MULTIPLAYER_COMMON_API NetworkEntityRpcMessage& operator =(NetworkEntityRpcMessage&& rhs);
        MULTIPLAYER_COMMON_API NetworkEntityRpcMessage& operator =(const NetworkEntityRpcMessage& rhs);
        MULTIPLAYER_COMMON_API bool operator ==(const NetworkEntityRpcMessage& rhs) const;
        MULTIPLAYER_COMMON_API bool operator !=(const NetworkEntityRpcMessage& rhs) const;

        //! Returns an estimated serialization footprint for this NetworkEntityRpcMessage.
        //! @return an estimated serialization footprint for this NetworkEntityRpcMessage
        MULTIPLAYER_COMMON_API uint32_t GetEstimatedSerializeSize() const;

        //! Gets the current value of RpcDeliveryType.
        //! @return the current value of RpcDeliveryType
        MULTIPLAYER_COMMON_API RpcDeliveryType GetRpcDeliveryType() const;

        //! Sets the current value for RpcDeliveryType.
        //! @param value the value to set RpcDeliveryType to
        MULTIPLAYER_COMMON_API void SetRpcDeliveryType(RpcDeliveryType value);

        //! Gets the current value of EntityId.
        //! @return the current value of EntityId
        MULTIPLAYER_COMMON_API NetEntityId GetEntityId() const;

        //! Gets the current value of EntityComponentType.
        //! @return the current value of EntityComponentType
        MULTIPLAYER_COMMON_API NetComponentId GetComponentId() const;

        //! Gets the current value of RpcIndex.
        //! @return the current value of RpcIndex
        MULTIPLAYER_COMMON_API RpcIndex GetRpcIndex() const;

        //! Writes the data contained inside a_Params to this NetworkEntityRpcMessage's blob buffer.
        //! @param params the parameters to save inside this NetworkEntityRpcMessage instance
        MULTIPLAYER_COMMON_API bool SetRpcParams(IRpcParamStruct& params);

        //! Reads the data contained inside this NetworkEntityRpcMessage's blob buffer and stores them in outParams.
        //! @param outParams the parameters instance to store to the resulting data inside
        MULTIPLAYER_COMMON_API bool GetRpcParams(IRpcParamStruct& outParams);

        //! Base serialize method for all serializable structures or classes to implement.
        //! @param serializer ISerializer instance to use for serialization
        //! @return boolean true for success, false for serialization failure
        MULTIPLAYER_COMMON_API bool Serialize(AzNetworking::ISerializer& serializer);

        //! Sets this RPC's reliable delivery flag.
        //! @param reliabilityType the reliability type for this RPC
        MULTIPLAYER_COMMON_API void SetReliability(ReliabilityType reliabilityType);

        //! Returns whether or not this RPC has been flagged for reliable delivery.
        //! @return the reliability type of this RPC
        MULTIPLAYER_COMMON_API ReliabilityType GetReliability() const;

    private:

        // Serialized payload data
        RpcDeliveryType m_rpcDeliveryType = RpcDeliveryType::None;
        NetEntityId     m_entityId        = InvalidNetEntityId;
        NetComponentId  m_componentId     = InvalidNetComponentId;
        RpcIndex        m_rpcIndex        = RpcIndex{ 0 };

        // Only allocated if we actually have data
        // This is to prevent blowing out stack memory if we declare an array of these EntityUpdateMessages
        AZStd::unique_ptr<AzNetworking::PacketEncodingBuffer> m_data;

        // Non-serialized RPC metadata
        ReliabilityType m_isReliable = ReliabilityType::Reliable;
    };
    using NetworkEntityRpcVector = AZStd::fixed_vector<NetworkEntityRpcMessage, MaxAggregateRpcMessages>;

    struct IRpcParamStruct
    {
        virtual ~IRpcParamStruct() {}
        virtual bool Serialize(AzNetworking::ISerializer& serializer) = 0;
    };

    struct ComponentRpcEmptyStruct
        : public IRpcParamStruct
    {
        bool Serialize(AzNetworking::ISerializer&) override { return true; }
    };
}
