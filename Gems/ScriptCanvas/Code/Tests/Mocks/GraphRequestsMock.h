/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzTest/AzTest.h>
#include <ScriptCanvas/Core/GraphBus.h>

namespace ScriptCanvasUnitTest
{
    using namespace ScriptCanvas;

    //! Every ScriptCanvas::GraphRequests function (the requests that RuntimeRequests had are part of it), as a handler a node finds
    //! on GraphRequestBus by its ScriptCanvasId.
    class GraphRequestsMock : public GraphRequestBus::Handler
    {
    public:
        MOCK_METHOD(bool, AddNode, (const AZ::EntityId&), (override));
        MOCK_METHOD(bool, RemoveNode, (const AZ::EntityId&), (override));
        MOCK_METHOD(bool, AddConnection, (const AZ::EntityId&), (override));
        MOCK_METHOD(bool, RemoveConnection, (const AZ::EntityId&), (override));
        MOCK_METHOD(bool, AddDependentAsset, (AZ::EntityId, const AZ::TypeId, const AZ::Data::AssetId), (override));
        MOCK_METHOD(bool, RemoveDependentAsset, (AZ::EntityId), (override));
        MOCK_METHOD(AZStd::vector<AZ::EntityId>, GetNodes, (), (const, override));
        MOCK_METHOD(AZStd::vector<AZ::EntityId>, GetConnections, (), (const, override));
        MOCK_METHOD(AZStd::vector<Endpoint>, GetConnectedEndpoints, (const Endpoint&), (const, override));
        MOCK_METHOD(bool, FindConnection, (AZ::Entity*&, const Endpoint&, const Endpoint&), (const, override));
        MOCK_METHOD(Slot*, FindSlot, (const Endpoint&), (const, override));
        MOCK_METHOD(AZ::Entity*, GetGraphEntity, (), (const, override));
        MOCK_METHOD(Graph*, GetGraph, (), (override));
        MOCK_METHOD(bool, Connect, (const AZ::EntityId&, const SlotId&, const AZ::EntityId&, const SlotId&), (override));
        MOCK_METHOD(bool, Disconnect, (const AZ::EntityId&, const SlotId&, const AZ::EntityId&, const SlotId&), (override));
        MOCK_METHOD(bool, ConnectByEndpoint, (const Endpoint&, const Endpoint&), (override));
        MOCK_METHOD((AZ::Outcome<void, AZStd::string>), CanCreateConnectionBetween, (const Endpoint&, const Endpoint&), (const, override));
        MOCK_METHOD((AZ::Outcome<void, AZStd::string>), CanConnectionExistBetween, (const Endpoint&, const Endpoint&), (const, override));
        MOCK_METHOD(bool, DisconnectByEndpoint, (const Endpoint&, const Endpoint&), (override));
        MOCK_METHOD(bool, DisconnectById, (const AZ::EntityId&), (override));
        MOCK_METHOD(AZStd::unordered_set<AZ::Entity*>, CopyItems, (const AZStd::unordered_set<AZ::Entity*>&), (override));
        MOCK_METHOD(void, AddItems, (const AZStd::unordered_set<AZ::Entity*>&), (override));
        MOCK_METHOD(void, RemoveItems, (const AZStd::unordered_set<AZ::Entity*>&), (override));
        MOCK_METHOD(AZStd::unordered_set<AZ::Entity*>, GetItems, (), (const, override));
        MOCK_METHOD(bool, AddItem, (AZ::Entity*), (override));
        MOCK_METHOD(bool, RemoveItem, (AZ::Entity*), (override));
        MOCK_METHOD(GraphData*, GetGraphData, (), (override));
        MOCK_METHOD(const GraphData*, GetGraphDataConst, (), (const, override));
        MOCK_METHOD(bool, AddGraphData, (const GraphData&), (override));
        MOCK_METHOD(void, RemoveGraphData, (const GraphData&), (override));
        MOCK_METHOD(bool, IsBatchAddingGraphData, (), (const, override));
        MOCK_METHOD(void, SetIsGraphObserved, (bool), (override));
        MOCK_METHOD(bool, IsGraphObserved, (), (const, override));
        MOCK_METHOD(VariableId, FindAssetVariableIdByRuntimeVariableId, (VariableId), (const, override));
        MOCK_METHOD(AZ::EntityId, FindAssetNodeIdByRuntimeNodeId, (AZ::EntityId), (const, override));
        MOCK_METHOD(AZ::Data::AssetId, GetAssetId, (), (const, override));
        MOCK_METHOD(GraphIdentifier, GetGraphIdentifier, (), (const, override));
        MOCK_METHOD(AZStd::string, GetAssetName, (), (const, override));
        MOCK_METHOD(Node*, FindNode, (AZ::EntityId), (const, override));
        MOCK_METHOD(AZ::EntityId, FindRuntimeNodeIdByAssetNodeId, (AZ::EntityId), (const, override));
        MOCK_METHOD(AZ::EntityId, GetRuntimeEntityId, (), (const, override));
        MOCK_METHOD((AZStd::pair< EndpointMapConstIterator, EndpointMapConstIterator >), GetConnectedEndpointIterators, (const Endpoint&), (const, override));
        MOCK_METHOD(bool, IsEndpointConnected, (const Endpoint&), (const, override));
        MOCK_METHOD(VariableData*, GetVariableData, (), (override));
        MOCK_METHOD(const VariableData*, GetVariableDataConst, (), (const, override));
        MOCK_METHOD(const GraphVariableMapping*, GetVariables, (), (const, override));
        MOCK_METHOD(GraphVariable*, FindVariable, (AZStd::string_view), (override));
        MOCK_METHOD(GraphVariable*, FindVariableById, (const VariableId&), (override));
        MOCK_METHOD(void, RefreshVariableReferences, (const VariableId&), (override));
    };
}
