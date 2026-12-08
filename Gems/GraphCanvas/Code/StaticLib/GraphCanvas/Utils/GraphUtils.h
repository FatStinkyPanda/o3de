/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <GraphCanvas/GraphCanvasWidgetsAPI.h>

#include <QPoint>
#include <QRect>

#include <AzCore/std/containers/set.h>
#include <AzCore/std/containers/unordered_set.h>
#include <AzCore/std/containers/list.h>

#include <GraphCanvas/Components/Slots/SlotBus.h>
#include <GraphCanvas/Components/Connections/ConnectionBus.h>
#include <GraphCanvas/Editor/EditorTypes.h>
#include <GraphCanvas/Types/Endpoint.h>
#include <GraphCanvas/Types/GraphCanvasGraphSerialization.h>

namespace GraphCanvas
{
    struct EndpointOrderingStruct
    {
        // Helper Functions
        struct Comparator
        {
            GRAPHCANVASWIDGETS_API bool operator()(const EndpointOrderingStruct& lhs, const EndpointOrderingStruct& rhs);
        };

        GRAPHCANVASWIDGETS_API static EndpointOrderingStruct ConstructOrderingInformation(const Endpoint& endpoint);
        GRAPHCANVASWIDGETS_API static EndpointOrderingStruct ConstructOrderingInformation(const SlotId& slotId);
        ////

        Endpoint m_endpoint;

        int m_displayGroupOrdering = 0;
        int m_slotDisplayOrdering = 0;
        ConnectionType m_connectionType = CT_Invalid;

        QPointF m_position;
    };    

    using OrderedEndpointSet = AZStd::set< EndpointOrderingStruct, EndpointOrderingStruct::Comparator >;

    class ScopedGraphUndoBlocker
    {
    public:
        GRAPHCANVASWIDGETS_API ScopedGraphUndoBlocker(const GraphId& graphId);
        GRAPHCANVASWIDGETS_API ~ScopedGraphUndoBlocker();

    private:
        GraphId m_graphId;
    };

    class ScopedGraphUndoBatch
    {
    public:
        GRAPHCANVASWIDGETS_API ScopedGraphUndoBatch(const GraphId& graphId);
        GRAPHCANVASWIDGETS_API ~ScopedGraphUndoBatch();

    private:
        GraphId m_graphId;
    };

    // This is just a way of parsing out information into various sections.
    //
    // Mainly used to find a 'chunk' representation of various nodes, including the input/output connections
    class GraphSubGraph
    {
    public:
        GraphSubGraph() = default;
        GRAPHCANVASWIDGETS_API GraphSubGraph(bool isNonConnectable);
        GRAPHCANVASWIDGETS_API GraphSubGraph(const NodeId& sourceNode, AZStd::unordered_set< NodeId >& searchableSceneMembers);

        GRAPHCANVASWIDGETS_API void Clear();

        bool IsNonConnectableSubGraph() const;

        AZStd::unordered_set< NodeId > m_containedNodes;
        AZStd::unordered_set< ConnectionId > m_containedConnections;

        AZStd::unordered_set< NodeId > m_innerNodes;
        AZStd::unordered_set< ConnectionId > m_innerConnections;

        AZStd::unordered_set< NodeId > m_entryNodes;
        AZStd::unordered_set< ConnectionId > m_entryConnections;

        AZStd::unordered_set< NodeId > m_exitNodes;
        AZStd::unordered_set< ConnectionId > m_exitConnections;

        // Only valid in the case of a connectable sub graph.
        QRectF m_sceneBoundingRect;

    private:

        bool IsInternalNode(NodeId currentEntity, const AZStd::unordered_set< NodeId >& searchableSceneMembers) const;

        bool m_isNonConnectable;
    };

    struct SubGraphParsingConfig
    {
        // List of Entity Id's to ignore.
        AZStd::unordered_set< AZ::EntityId > m_ignoredGraphMembers;

        // Whether or not to make a SubGraph containing all of the non-connectable elements
        bool m_createNonConnectableSubGraph = false;        
    };

    struct SubGraphParsingResult
    {
        SubGraphParsingResult()
            // True dneotes that this graph contains non-connectable elements
            : m_nonConnectableGraph(true)
        {
        }

        void Clear()
        {
            m_nonConnectableGraph.Clear();
            m_subGraphs.clear();
        }

        GraphSubGraph m_nonConnectableGraph;
        AZStd::list< GraphSubGraph > m_subGraphs;
    };

    struct CreateConnectionsBetweenConfig
    {
        enum class CreationType
        {
            // Will create a single connection, and then stop(1 connection)
            SingleConnection,

            // Tries to connect highest priority elements to each other in a single element fashion.
            // Whenever an element is used, it is removed from the pool of available possibilities.
            // (1:1 connections at best)
            SinglePass,

            // Tries every permutation of the connections and lets whatever succeeds succeed.
            // (1:N connections)
            FullyConnected,
        };

        AZStd::unordered_set< ConnectionId > m_createdConnections;
        CreationType m_connectionType = CreationType::FullyConnected;

        bool m_createModelConnections = false;
    };    

    struct AlignConfig;

    struct FocusConfig
    {
        enum class SpacingType
        {
            Scalar,
            FixedAmount,
            GridStep
        };

        SpacingType m_spacingType = SpacingType::Scalar;
        float m_spacingAmount = 2.0f;
    };

    struct OpportunisticSpliceResult
    {
        AZStd::unordered_set< ConnectionId > m_createdConnections;
        AZStd::vector< ConnectionEndpoints > m_removedConnections;
    };

    struct ConnectionSpliceConfig
    {
        Endpoint m_splicedSourceEndpoint;
        Endpoint m_splicedTargetEndpoint;

        bool m_allowOpportunisticConnections = false;
        OpportunisticSpliceResult m_opportunisticSpliceResult;
    };    

    struct NodeDetachConfig
    {
        NodeDetachConfig() = default;

        NodeDetachConfig(const NodeId& nodeId)
            : m_nodeId(nodeId)
        {
        }

        NodeId                           m_nodeId;

        ListingType                      m_listingType = ListingType::ExclusiveList;
        AZStd::unordered_set< SlotType > m_typeListing;
    };

    struct HideSlotConfig
    {
        TypeListingConfiguration<SlotGroup>         m_slotGroupListing;
        TypeListingConfiguration<ConnectionType>    m_connectionTypeListing;
        TypeListingConfiguration<SlotType>          m_slotTypeListing;
    };

    class GraphUtils
    {
    public:
        enum class VerticalAlignment
        {
            Top,
            Middle,
            Bottom,
            None
        };

        enum class HorizontalAlignment
        {
            Left,
            Center,
            Right,
            None
        };

        enum class CalculationType
        {
            Floor,
            Round,
            Ceiling
        };

    public:
        GRAPHCANVASWIDGETS_API static bool IsConnectableNode(const NodeId& entityId);
        static bool IsNodeOrWrapperSelected(const NodeId& nodeId);
        GRAPHCANVASWIDGETS_API static bool IsSpliceableConnection(const ConnectionId& connectionId);

        GRAPHCANVASWIDGETS_API static bool IsConnection(const AZ::EntityId& graphMemberId);
        GRAPHCANVASWIDGETS_API static bool IsNode(const AZ::EntityId& graphMemberId);
        GRAPHCANVASWIDGETS_API static bool IsNodeWrapped(const NodeId& nodeId);

        GRAPHCANVASWIDGETS_API static bool IsWrapperNode(const AZ::EntityId& graphMemberId);
        GRAPHCANVASWIDGETS_API static bool IsSlot(const AZ::EntityId& graphMemberId);
        GRAPHCANVASWIDGETS_API static bool IsSlotVisible(const SlotId& slotId);
        GRAPHCANVASWIDGETS_API static bool IsSlotHideable(const SlotId& slotId);
        static bool IsSlotConnectionType(const SlotId& slotId, ConnectionType connectionType);
        static bool IsSlotType(const SlotId& slotId, SlotType slotType);
        GRAPHCANVASWIDGETS_API static bool IsSlot(const SlotId& slotId, SlotType slotType, ConnectionType connectionType);
        GRAPHCANVASWIDGETS_API static bool IsGroupableElement(const AZ::EntityId& graphMemberId);

        GRAPHCANVASWIDGETS_API static bool IsNodeGroup(const AZ::EntityId& graphMemberId);
        GRAPHCANVASWIDGETS_API static bool IsCollapsedNodeGroup(const AZ::EntityId& graphMemberId);

        GRAPHCANVASWIDGETS_API static bool IsComment(const AZ::EntityId& graphMemberId);
        GRAPHCANVASWIDGETS_API static bool IsBookmarkAnchor(const AZ::EntityId& graphMemberId);

        GRAPHCANVASWIDGETS_API static AZ::EntityId CreateGroupForElements(const AZ::EntityId& graphId, const AZStd::vector<AZ::EntityId>& memberIds, AZ::Vector2 startingPoint = AZ::Vector2(0,0));
        static void ResizeGroupToElements(const AZ::EntityId& groupId, const AZStd::vector<AZ::EntityId>& memberIds);

        GRAPHCANVASWIDGETS_API static AZ::Vector2 FindMinorStep(const AZ::EntityId& graphId);
        static AZ::Vector2 FindMajorStep(const AZ::EntityId& graphId);

        GRAPHCANVASWIDGETS_API static NodeId FindOutermostNode(const AZ::EntityId& graphMemberId);
        GRAPHCANVASWIDGETS_API static void DeleteOutermostNode(const GraphId& graphId, const AZ::EntityId& graphMemberId);

        GRAPHCANVASWIDGETS_API static AZStd::unordered_set< Endpoint > RemapEndpointForModel(const Endpoint& endpoint);
        
        GRAPHCANVASWIDGETS_API static void ParseMembersForSerialization(GraphSerialization& graphData, const AZStd::unordered_set< AZ::EntityId >& memberIds);
        
        GRAPHCANVASWIDGETS_API static SubGraphParsingResult ParseSceneMembersIntoSubGraphs(const AZStd::vector< NodeId >& sourceSceneMembers, const SubGraphParsingConfig& subGraphParsingConfig);

        GRAPHCANVASWIDGETS_API static bool IsValidModelConnection(const GraphId& graphId, const Endpoint& sourceEndpoint, const Endpoint& targetEndpoint);
        GRAPHCANVASWIDGETS_API static ConnectionValidationTooltip GetModelConnnectionValidityToolTip(const GraphId& graphId, const Endpoint& sourceEndpoint, const Endpoint& targetEndpoint);

        GRAPHCANVASWIDGETS_API static bool CreateModelConnection(const GraphId& graphId, const ConnectionId& connectionId, const Endpoint& sourceEndpoint, const Endpoint& targetEndpoint);

        GRAPHCANVASWIDGETS_API static AZStd::unordered_set< ConnectionId > FindConnectionsForNodes(const AZStd::unordered_set<NodeId>& nodeIds, bool internalConnectionsOnly);

        GRAPHCANVASWIDGETS_API static bool SpliceNodeOntoConnection(const NodeId& node, const ConnectionId& connectionId, ConnectionSpliceConfig& spliceConfiguration);
        GRAPHCANVASWIDGETS_API static bool SpliceSubGraphOntoConnection(const GraphSubGraph& subGraph, const ConnectionId& connectionId);

        GRAPHCANVASWIDGETS_API static void DetachNodeAndStitchConnections(const NodeDetachConfig& nodeDetatchConfig);
        GRAPHCANVASWIDGETS_API static void DetachSubGraphAndStitchConnections(const GraphSubGraph& subGraph);

        GRAPHCANVASWIDGETS_API static bool CreateConnectionsBetween(const AZStd::vector< Endpoint >& endpoints, const AZ::EntityId& targetNode, CreateConnectionsBetweenConfig& creationConfig);

        GRAPHCANVASWIDGETS_API static AZStd::unordered_set< GraphCanvas::ConnectionId > CreateOpportunisticConnectionsBetween(const Endpoint& initializingEndpoint, const Endpoint& opportunisticEndpoint);
        static OpportunisticSpliceResult CreateOpportunisticsConnectionsForSplice(const GraphId& graphId, const AZStd::vector< ConnectionEndpoints >& connectedEndpoints , const NodeId& splicedNode);

        GRAPHCANVASWIDGETS_API static QRectF AlignNodes(const AZStd::vector< AZ::EntityId >& memberIds, const AlignConfig& alignConfig, QRectF overallBoundingRect = QRectF());
        static void OrganizeNodes(const AZStd::vector< AZ::EntityId >& memberIds, const AlignConfig& alignConfig);

        GRAPHCANVASWIDGETS_API static void FocusOnElements(const AZStd::vector< AZ::EntityId >& memberIds, const FocusConfig& focusConfig);

        GRAPHCANVASWIDGETS_API static void FindConnectedNodes(const AZStd::vector<AZ::EntityId>& seedNodeIds, AZStd::unordered_set<AZ::EntityId>& connectedNodes, const AZStd::unordered_set<ConnectionType>& connectionTypes);

        static AZStd::unordered_set<NodeId> FindTerminalForNodeChain(const AZStd::vector<AZ::EntityId>& nodeIds, ConnectionType searchDirection);

        GRAPHCANVASWIDGETS_API static void SanityCheckEnabledState(AZ::EntityId nodeId);
        GRAPHCANVASWIDGETS_API static void SetNodesEnabledState(const AZStd::unordered_set<NodeId>& nodeIds, RootGraphicsItemEnabledState enabledState);

        GRAPHCANVASWIDGETS_API static bool CanHideEndpoint(const Endpoint& endpoint, const HideSlotConfig& slotConfig);

        GRAPHCANVASWIDGETS_API static void AlignSlotForConnection(const GraphCanvas::Endpoint& moveableEndpoint, const GraphCanvas::Endpoint& fixedEndpoint);

        GRAPHCANVASWIDGETS_API static QPointF CalculateAnchorPoint(const QPointF& position, const AZ::Vector2& anchorPoint, const QRectF& boundingBox);
        GRAPHCANVASWIDGETS_API static QPointF CalculateGridSnapPosition(const QPointF& position, const AZ::Vector2& anchorPoint, const QRectF& boundingBox, const AZ::Vector2& gridStep, CalculationType calculationType = CalculationType::Round);

        GRAPHCANVASWIDGETS_API static void AddElementToGroup(const AZ::EntityId& memberId, const AZ::EntityId& groupTarget);

        GRAPHCANVASWIDGETS_API static AZ::EntityId FindVisibleElement(const AZ::EntityId& memberId);

        static bool UngroupGroup(const GraphId& graphId, AZ::EntityId groupElement);

    private:
        static ConnectionId CreateUnknownConnection(const GraphId& graphId, const Endpoint& firstEndpoint, const Endpoint& secondEndpoint);
        static void ParseConnectionsForSerialization(GraphSerialization& graphData, const AZStd::unordered_set< ConnectionId >& connectionIds);

        static QRectF CalculateAlignedPosition(const AlignConfig& alignConfig, QRectF boundingBox, QPointF movementDirection, const AZStd::vector< QRectF >& collidableObjects, const AZ::Vector2& spacing, const AZ::Vector2& overlapSpacing);

        static QRectF AlignBoundingBoxToGrid(const QRectF& boundingBox, const AZ::Vector2& stepSize);

        static void PropagateNewEnabledState(AZStd::unordered_set<AZ::EntityId> unexploredNodes);
    };

    struct AlignConfig
    {
        AlignConfig() = default;

        AlignConfig(GraphUtils::VerticalAlignment verAlign, GraphUtils::HorizontalAlignment horAlign)
            : m_verAlign(verAlign)
            , m_horAlign(horAlign)
        {
        }

        GraphUtils::VerticalAlignment m_verAlign = GraphUtils::VerticalAlignment::None;
        GraphUtils::HorizontalAlignment m_horAlign = GraphUtils::HorizontalAlignment::None;

        AZStd::unordered_set< AZ::EntityId > m_ignoreNodes;

        AZStd::chrono::milliseconds m_alignTime = AZStd::chrono::milliseconds(250);
    };

    struct NodeOrderingStruct
    {
        struct Comparator
        {
            Comparator() = default;
            Comparator(const QRectF& boundingRect, const AlignConfig& alignConfig);

            bool operator()(const NodeOrderingStruct& lhs, const NodeOrderingStruct& rhs) const;

            QPointF m_targetPoint;
            AlignConfig m_alignConfig;
        };

        NodeOrderingStruct(const NodeId& nodeId, const AZ::Vector2& anchorPoint);
        NodeOrderingStruct(const NodeId& nodeId, const AZ::Vector2& anchorPoint, const QRectF& boundingBox);

        NodeId  m_nodeId;
        QRectF  m_boundingBox;
        QPointF m_anchorPoint;

    private:

        void CalculateAnchorPoint(const AZ::Vector2& anchorPoint);
    };

    typedef AZStd::set< NodeOrderingStruct, NodeOrderingStruct::Comparator > OrderedNodeStruct;

    struct SubGraphOrderingStruct
    {
        struct Comparator
        {
            Comparator() = default;
            Comparator(const QRectF& overallBoundingRect, const AlignConfig& alignConfig);

            bool operator()(const SubGraphOrderingStruct& lhs, const SubGraphOrderingStruct& rhs) const;

            QPointF m_targetPoint;
            AlignConfig m_alignConfig;
        };        

        SubGraphOrderingStruct();
        SubGraphOrderingStruct(const QRectF& overallBoundingRect, const GraphSubGraph& subGraph, const AlignConfig& alignConfig);
        
        const GraphSubGraph* m_subGraph;
        QRectF m_graphBoundingRect;
        QPointF m_anchorPoint;

        QPointF m_averagePoint;

        OrderedNodeStruct m_orderedNodes;
    };

    class NodeFocusCyclingHelper
    {
    public:

        GRAPHCANVASWIDGETS_API NodeFocusCyclingHelper();

        GRAPHCANVASWIDGETS_API bool IsConfigured() const;
        GRAPHCANVASWIDGETS_API void Clear();

        GRAPHCANVASWIDGETS_API void SetActiveGraph(const GraphId& graphId);
        GRAPHCANVASWIDGETS_API void SetNodes(const AZStd::vector<NodeId>& nodes);

        GRAPHCANVASWIDGETS_API void CycleToNextNode();
        GRAPHCANVASWIDGETS_API void CycleToPreviousNode();

    private:

        void ParseNodes();
        void FocusOnNode(const NodeId& nodeId);

        ViewId m_viewId;
        GraphId m_graphId;

        AZStd::vector<NodeId> m_sourceNodes;
        
        int                            m_cycleOffset;
        NodeOrderingStruct::Comparator m_comparator;
        AZStd::vector<NodeOrderingStruct> m_sortedNodes;
    };
}
