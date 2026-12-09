/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <ScriptCanvas/ScriptCanvasEditorAPI.h>

#include <AzCore/std/containers/unordered_map.h>
#include <AzToolsFramework/UI/Notifications/ToastBus.h>
#include <ScriptCanvas/Core/Graph.h>
#include <ScriptCanvas/Bus/GraphBus.h>
#include <ScriptCanvas/Bus/NodeIdPair.h>
#include <ScriptCanvas/Bus/RequestBus.h>
#include <ScriptCanvas/GraphCanvas/NodeDescriptorBus.h>
#include <ScriptCanvas/Utils/VersioningUtils.h>

#include <Editor/GraphCanvas/DataInterfaces/ScriptCanvasVariableDataInterface.h>

#include <Editor/Include/ScriptCanvas/Bus/EditorScriptCanvasBus.h>
#include <Editor/Include/ScriptCanvas/Components/EditorUtils.h>
#include <Editor/Undo/ScriptCanvasGraphCommand.h>

#include <GraphCanvas/Components/Connections/ConnectionBus.h>
#include <GraphCanvas/Components/EntitySaveDataBus.h>
#include <GraphCanvas/Components/Nodes/Wrapper/WrapperNodeBus.h>
#include <GraphCanvas/Components/SceneBus.h>
#include <GraphCanvas/Components/Slots/Data/DataSlotBus.h>
#include <GraphCanvas/Types/GraphCanvasGraphSerialization.h>
#include <GraphCanvas/Editor/GraphModelBus.h>

#include <GraphCanvas/Widgets/NodePropertyBus.h>

#include <Editor/Include/ScriptCanvas/Components/GraphUpgrade.h>
#include <Editor/Assets/ScriptCanvasUndoHelper.h>

namespace AZ
{
    class ReflectContext;
}
namespace ScriptCanvas
{
    struct NodeReplacementConfiguration;
}

namespace ScriptCanvasEditor
{
    //! EditorGraph is the editor version of the ScriptCanvas::Graph component that is activated when executing the script canvas engine
    class EditorGraph
        : public ScriptCanvas::Graph
        , private NodeCreationNotificationBus::Handler
        , private SceneCounterRequestBus::Handler
        , private EditorGraphRequestBus::Handler
        , private GraphCanvas::GraphModelRequestBus::Handler
        , private GraphCanvas::SceneNotificationBus::Handler
        , private GraphItemCommandNotificationBus::Handler
        , private AzToolsFramework::ToastNotificationBus::MultiHandler
        , private GeneralEditorNotificationBus::Handler
        , private AZ::SystemTickBus::Handler
    {
    private:

        friend class Start;
        friend class PreRequisites;
        friend class PreventUndo;
        friend class CollectData;
        friend class ReplaceDeprecatedNodes;
        friend class RemapConnections;
        friend class VerifySaveDataVersion;
        friend class SanityChecks;
        friend class UpgradeScriptEvents;
        friend class UpdateOutOfDateNodes;
        friend class BuildGraphCanvasMapping;
        friend class FixLeakedData;
        friend class RestoreUndo;
        friend class DisplayReport;
        friend class Finalize;

        typedef AZStd::unordered_map< AZ::EntityId, AZ::EntityId > WrappedNodeGroupingMap;

        struct CRCCache
        {
            AZ_TYPE_INFO(CRCCache, "{59798D92-94AD-4A08-8F38-D5975B0DC33B}");

            CRCCache()
                : m_cacheCount(0)
            {
            }

            CRCCache(const AZStd::string& cacheString)
                : m_cacheValue(cacheString)
                , m_cacheCount(1)
            {

            }

            AZStd::string m_cacheValue;
            int m_cacheCount;
        };

    public:
        AZ_COMPONENT(EditorGraph, "{4D755CA9-AB92-462C-B24F-0B3376F19967}", ScriptCanvas::Graph);

        static ScriptCanvas::DataPtr Create();

        SCRIPTCANVAS_EDITOR_API static void Reflect(AZ::ReflectContext* context);

        EditorGraph(const ScriptCanvas::ScriptCanvasId& scriptCanvasId = AZ::Entity::MakeId())
            : ScriptCanvas::Graph(scriptCanvasId)
            , m_variableCounter(0)
            , m_graphCanvasSceneEntity(nullptr)
            , m_ignoreSaveRequests(false)
            , m_graphCanvasSaveVersion(GraphCanvas::EntitySaveDataContainer::CurrentVersion)
            , m_upgradeSM(this)
        {}

        SCRIPTCANVAS_EDITOR_API ~EditorGraph() override;

        SCRIPTCANVAS_EDITOR_API void Activate() override;
        SCRIPTCANVAS_EDITOR_API void Deactivate() override;

        static const char* GetMimeType()
        {
            return "application/x-o3de-scriptcanvas";
        }

        static const char* GetWrappedNodeGroupingMimeType()
        {
            return "application/x-03de-scriptcanvas-wrappednodegrouping";
        }

        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided)
        {
            ScriptCanvas::Graph::GetProvidedServices(provided);
            provided.push_back(AZ_CRC_CE("EditorScriptCanvasService"));
        }

        static void GetRequiredServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& required)
        {
        }

        static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible)
        {
            ScriptCanvas::Graph::GetIncompatibleServices(incompatible);
            incompatible.push_back(AZ_CRC_CE("EditorScriptCanvasService"));
        }

        // SceneCounterRequestBus
        SCRIPTCANVAS_EDITOR_API AZ::u32 GetNewVariableCounter() override;
        SCRIPTCANVAS_EDITOR_API void ReleaseVariableCounter(AZ::u32 variableCounter) override;
        ////

        // GraphCanvas::GraphModelRequestBus
        SCRIPTCANVAS_EDITOR_API void RequestUndoPoint() override;

        SCRIPTCANVAS_EDITOR_API void RequestPushPreventUndoStateUpdate() override;
        SCRIPTCANVAS_EDITOR_API void RequestPopPreventUndoStateUpdate() override;

        SCRIPTCANVAS_EDITOR_API void TriggerUndo() override;
        SCRIPTCANVAS_EDITOR_API void TriggerRedo() override;

        SCRIPTCANVAS_EDITOR_API void EnableNodes(const AZStd::unordered_set< GraphCanvas::NodeId >& nodeIds) override;
        SCRIPTCANVAS_EDITOR_API void DisableNodes(const AZStd::unordered_set< GraphCanvas::NodeId >& nodeIds) override;

        SCRIPTCANVAS_EDITOR_API GraphCanvas::NodePropertyDisplay* CreateDataSlotPropertyDisplay(const AZ::Uuid& dataType, const AZ::EntityId& nodeId, const AZ::EntityId& slotId) const override;
        SCRIPTCANVAS_EDITOR_API GraphCanvas::NodePropertyDisplay* CreatePropertySlotPropertyDisplay(const AZ::Crc32& propertyId, const AZ::EntityId& nodeId, const AZ::EntityId& slotId) const override;

        SCRIPTCANVAS_EDITOR_API void DisconnectConnection(const GraphCanvas::ConnectionId& connectionId) override;
        SCRIPTCANVAS_EDITOR_API bool CreateConnection(const GraphCanvas::ConnectionId& connectionId, const GraphCanvas::Endpoint& sourcePoint, const GraphCanvas::Endpoint& targetPoint) override;

        // Adds or removes an implicit execution connection between the nodes these endpoints are connected if necessary
        SCRIPTCANVAS_EDITOR_API void UpdateCorrespondingImplicitConnection(const ScriptCanvas::Endpoint& sourceEndpoint, const ScriptCanvas::Endpoint& targetEndpoint);

        SCRIPTCANVAS_EDITOR_API bool IsValidConnection(const GraphCanvas::Endpoint& sourcePoint, const GraphCanvas::Endpoint& targetPoint) const override;

        SCRIPTCANVAS_EDITOR_API AZStd::string GetDataTypeString(const AZ::Uuid& typeId) override;

        SCRIPTCANVAS_EDITOR_API void OnRemoveUnusedNodes() override;
        SCRIPTCANVAS_EDITOR_API void OnRemoveUnusedElements() override;

        SCRIPTCANVAS_EDITOR_API bool AllowReset(const GraphCanvas::Endpoint& endpoint) const override;

        SCRIPTCANVAS_EDITOR_API void ResetSlotToDefaultValue(const GraphCanvas::Endpoint& endpoint) override;
        SCRIPTCANVAS_EDITOR_API void ResetReference(const GraphCanvas::Endpoint& endpoint) override;
        SCRIPTCANVAS_EDITOR_API void ResetProperty(const GraphCanvas::NodeId& nodeId, const AZ::Crc32& propertyId) override;

        SCRIPTCANVAS_EDITOR_API void RemoveSlot(const GraphCanvas::Endpoint& endpoint) override;
        SCRIPTCANVAS_EDITOR_API bool IsSlotRemovable(const GraphCanvas::Endpoint& endpoint) const override;

        SCRIPTCANVAS_EDITOR_API bool ConvertSlotToReference(const GraphCanvas::Endpoint& endpoint, bool isNewSlot = false) override;
        SCRIPTCANVAS_EDITOR_API bool CanConvertSlotToReference(const GraphCanvas::Endpoint& endpoint, bool isNewSlot = false) override;
        SCRIPTCANVAS_EDITOR_API GraphCanvas::CanHandleMimeEventOutcome CanHandleReferenceMimeEvent(const GraphCanvas::Endpoint& endpoint, const QMimeData* mimeData) override;
        SCRIPTCANVAS_EDITOR_API bool HandleReferenceMimeEvent(const GraphCanvas::Endpoint& endpoint, const QMimeData* mimeData) override;
        SCRIPTCANVAS_EDITOR_API bool CanPromoteToVariable(const GraphCanvas::Endpoint& endpoint, bool isNewSlot = false) const override;
        SCRIPTCANVAS_EDITOR_API bool PromoteToVariableAction(const GraphCanvas::Endpoint& endpoint, bool isNewSlot = false) override;
        SCRIPTCANVAS_EDITOR_API bool SynchronizeReferences(const GraphCanvas::Endpoint& sourceEndpoint, const GraphCanvas::Endpoint& targetEndpoint) override;

        SCRIPTCANVAS_EDITOR_API bool ConvertSlotToValue(const GraphCanvas::Endpoint& endpoint) override;
        SCRIPTCANVAS_EDITOR_API bool CanConvertSlotToValue(const GraphCanvas::Endpoint& endpoint) override;
        SCRIPTCANVAS_EDITOR_API GraphCanvas::CanHandleMimeEventOutcome CanHandleValueMimeEvent(const GraphCanvas::Endpoint& endpoint, const QMimeData* mimeData) override;
        SCRIPTCANVAS_EDITOR_API bool HandleValueMimeEvent(const GraphCanvas::Endpoint& endpoint, const QMimeData* mimeData) override;

        SCRIPTCANVAS_EDITOR_API GraphCanvas::SlotId RequestExtension(const GraphCanvas::NodeId& nodeId, const GraphCanvas::ExtenderId& extenderId, GraphModelRequests::ExtensionRequestReason) override;
        SCRIPTCANVAS_EDITOR_API void ExtensionCancelled(const GraphCanvas::NodeId& nodeId, const GraphCanvas::ExtenderId& extenderId) override;
        SCRIPTCANVAS_EDITOR_API void FinalizeExtension(const GraphCanvas::NodeId& nodeId, const GraphCanvas::ExtenderId& extenderId) override;

        SCRIPTCANVAS_EDITOR_API void AddBreakpoints(const AZStd::unordered_set<GraphCanvas::NodeId>& nodeIds) override;

        SCRIPTCANVAS_EDITOR_API bool ShouldWrapperAcceptDrop(const GraphCanvas::NodeId& wrapperNode, const QMimeData* mimeData) const override;

        SCRIPTCANVAS_EDITOR_API void AddWrapperDropTarget(const GraphCanvas::NodeId& wrapperNode) override;
        SCRIPTCANVAS_EDITOR_API void RemoveWrapperDropTarget(const GraphCanvas::NodeId& wrapperNode) override;
        ////

        // SceneNotificationBus
        SCRIPTCANVAS_EDITOR_API void OnEntitiesSerialized(GraphCanvas::GraphSerialization& serializationTarget) override;
        SCRIPTCANVAS_EDITOR_API void OnEntitiesDeserialized(const GraphCanvas::GraphSerialization& serializationSource) override;
        SCRIPTCANVAS_EDITOR_API void OnPreNodeDeleted(const AZ::EntityId& nodeId) override;
        SCRIPTCANVAS_EDITOR_API void OnPreConnectionDeleted(const AZ::EntityId& nodeId) override;

        SCRIPTCANVAS_EDITOR_API void OnUnknownPaste(const QPointF& scenePos) override;

        SCRIPTCANVAS_EDITOR_API void OnSelectionChanged() override;

        SCRIPTCANVAS_EDITOR_API void PostDeletionEvent() override;
        SCRIPTCANVAS_EDITOR_API void PostCreationEvent() override;
        SCRIPTCANVAS_EDITOR_API void OnPasteBegin() override;
        SCRIPTCANVAS_EDITOR_API void OnPasteEnd() override;

        SCRIPTCANVAS_EDITOR_API void OnViewRegistered() override;
        /////////////////////////////////////////////////////////////////////////////////////////////

        //! NodeCreationNotifications
        SCRIPTCANVAS_EDITOR_API void OnGraphCanvasNodeCreated(const AZ::EntityId& nodeId) override;
        ///////////////////////////

        SCRIPTCANVAS_EDITOR_API void CreateGraphCanvasScene() override;
        SCRIPTCANVAS_EDITOR_API void ClearGraphCanvasScene() override;
        SCRIPTCANVAS_EDITOR_API void DisplayGraphCanvasScene() override;

        /////
        enum UpgradeRequest
        {
            IfOutOfDate,
            Forced
        };
        bool UpgradeGraph(SourceHandle source, UpgradeRequest upgradeRequest, const UpgradeGraphConfig& upgradeConfig);
        void ConnectGraphCanvasBuses();
        void DisconnectGraphCanvasBuses();
        ///////

        // SystemTickBus
        SCRIPTCANVAS_EDITOR_API void OnSystemTick() override;
        ////

        // EditorGraphRequestBus
        SCRIPTCANVAS_EDITOR_API void OnGraphCanvasSceneVisible() override;

        SCRIPTCANVAS_EDITOR_API GraphCanvas::GraphId GetGraphCanvasGraphId() const override;

        SCRIPTCANVAS_EDITOR_API AZStd::unordered_map< AZ::EntityId, GraphCanvas::EntitySaveDataContainer* > GetGraphCanvasSaveData() override;
        SCRIPTCANVAS_EDITOR_API void UpdateGraphCanvasSaveData(const AZStd::unordered_map< AZ::EntityId, GraphCanvas::EntitySaveDataContainer* >& saveData) override;

        SCRIPTCANVAS_EDITOR_API NodeIdPair CreateCustomNode(const AZ::Uuid& typeId, const AZ::Vector2& position) override;

        SCRIPTCANVAS_EDITOR_API void AddCrcCache(const AZ::Crc32& crcValue, const AZStd::string& cacheString) override;
        SCRIPTCANVAS_EDITOR_API void RemoveCrcCache(const AZ::Crc32& crcValue) override;
        SCRIPTCANVAS_EDITOR_API AZStd::string DecodeCrc(const AZ::Crc32& crcValue) override;

        SCRIPTCANVAS_EDITOR_API void ClearHighlights() override;
        SCRIPTCANVAS_EDITOR_API void HighlightMembersFromTreeItem(const GraphCanvas::GraphCanvasTreeItem* treeItem) override;
        SCRIPTCANVAS_EDITOR_API void HighlightVariables(const AZStd::unordered_set< ScriptCanvas::VariableId>& variableIds) override;
        SCRIPTCANVAS_EDITOR_API void HighlightNodes(const AZStd::vector<NodeIdPair>& nodes) override;

        SCRIPTCANVAS_EDITOR_API AZStd::vector<NodeIdPair> GetNodesOfType(const ScriptCanvas::NodeTypeIdentifier&) override;
        SCRIPTCANVAS_EDITOR_API AZStd::vector<NodeIdPair> GetVariableNodes(const ScriptCanvas::VariableId&) override;

        SCRIPTCANVAS_EDITOR_API void RemoveUnusedVariables() override;

        SCRIPTCANVAS_EDITOR_API bool CanConvertVariableNodeToReference(const GraphCanvas::NodeId& nodeId) override;
        SCRIPTCANVAS_EDITOR_API bool ConvertVariableNodeToReference(const GraphCanvas::NodeId& nodeId) override;
        SCRIPTCANVAS_EDITOR_API bool ConvertReferenceToVariableNode(const GraphCanvas::Endpoint& endpoint) override;

        SCRIPTCANVAS_EDITOR_API void QueueVersionUpdate(const AZ::EntityId& graphCanvasNodeId) override;

        SCRIPTCANVAS_EDITOR_API bool CanExposeEndpoint(const GraphCanvas::Endpoint& endpoint) override;

        SCRIPTCANVAS_EDITOR_API ScriptCanvas::Endpoint ConvertToScriptCanvasEndpoint(const GraphCanvas::Endpoint& endpoint) const override;
        SCRIPTCANVAS_EDITOR_API GraphCanvas::Endpoint ConvertToGraphCanvasEndpoint(const ScriptCanvas::Endpoint& endpoint) const override;

        SCRIPTCANVAS_EDITOR_API void SetOriginalToNewIdsMap(const AZStd::unordered_map<AZ::EntityId, AZ::EntityId>& originalIdToNewIds) override;
        SCRIPTCANVAS_EDITOR_API void GetOriginalToNewIdsMap(AZStd::unordered_map<AZ::EntityId, AZ::EntityId>& originalIdToNewIdsOut) const override;
        SCRIPTCANVAS_EDITOR_API AZ::EntityId FindNewIdFromOriginal(const AZ::EntityId& originalId) const override;
        SCRIPTCANVAS_EDITOR_API AZ::EntityId FindOriginalIdFromNew(const AZ::EntityId& newId) const override;
        ////

        bool OnVersionConversionBegin(ScriptCanvas::Node& node);
        void OnVersionConversionEnd(ScriptCanvas::Node& node);

        // EntitySaveDataGraphActionBus
        SCRIPTCANVAS_EDITOR_API void OnSaveDataDirtied(const AZ::EntityId& savedElement) override;
        ////

        // Save Information Conversion
        bool NeedsSaveConversion() const;
        void ConvertSaveFormat();

        void ConstructSaveData();
        ////

        // ToastNotifications
        SCRIPTCANVAS_EDITOR_API void OnToastInteraction() override;
        SCRIPTCANVAS_EDITOR_API void OnToastDismissed() override;
        ////

        // GeneralEditorNotificationBus
        SCRIPTCANVAS_EDITOR_API void OnUndoRedoEnd() override;
        ////

        SCRIPTCANVAS_EDITOR_API void ReportError(const ScriptCanvas::Node& node, const AZStd::string& errorSource, const AZStd::string& errorMessage) override;

        const GraphStatisticsHelper& GetNodeUsageStatistics() const;

    protected:
        SCRIPTCANVAS_EDITOR_API void PostRestore(const UndoData& restoredData) override;

        void UnregisterToast(const AzToolsFramework::ToastId& toastId);

        EditorGraph(const EditorGraph&) = delete;

        void DisplayUpdateToast();

        AZ::EntityId          ConvertToScriptCanvasNodeId(const GraphCanvas::NodeId& nodeId) const;

        GraphCanvas::NodePropertyDisplay* CreateDisplayPropertyForSlot(const AZ::EntityId& scriptCanvasNodeId, const ScriptCanvas::SlotId& scriptCanvasSlotId) const;

        void SignalDirty();

        void HighlightNodesByType(const ScriptCanvas::NodeTypeIdentifier& nodeTypeIdentifier);
        void HighlightEBusNodes(const ScriptCanvas::EBusBusId& busId, const ScriptCanvas::EBusEventId& eventId);
        void HighlightScriptEventNodes(const ScriptCanvas::EBusBusId& busId, const ScriptCanvas::EBusEventId& eventId);
        void HighlightScriptCanvasEntity(const AZ::EntityId& scriptCanvasId);

        AZ::EntityId FindGraphCanvasSlotId(const AZ::EntityId& graphCanvasNodeId, const ScriptCanvas::SlotId& slotId);
        bool ConfigureConnectionUserData(const ScriptCanvas::Endpoint& sourceEndpoint, const ScriptCanvas::Endpoint& targetEndpoint, GraphCanvas::ConnectionId connectionId);

        void HandleQueuedUpdates();
        bool IsNodeVersionConverting(const AZ::EntityId& graphCanvasNodeId) const;

        // Function Definition Node Extension
        void HandleFunctionDefinitionExtension(ScriptCanvas::Node* node, GraphCanvas::SlotId graphCanvasSlotId, const GraphCanvas::NodeId& nodeId);

        // Live node replacement, that is, completely swap out a node, while the user is actively editing (rather then when opening or
        // versioning a graph). The default intention is to retain as much connection and data as is remotely appropriate.
        struct LiveSlotInfo
        {
            ScriptCanvas::SlotState state;
            AZStd::vector<ScriptCanvas::Endpoint> connections;
            AZStd::vector<AZStd::string> connectionNames;
            bool isGetSetVariableDataSlot = false;
            ScriptCanvas::Endpoint oldEndpoint;
            ScriptCanvas::Endpoint newEndpoint;
        };

        using LiveSlotStates = AZStd::vector<LiveSlotInfo>;
        struct ReplacementInfo
        {
            ScriptCanvas::NodeReplacementConfiguration config;
            LiveSlotStates slotStates;
            AZ::EntityId oldNodeId;
        };

        using ReplacementInfoByNode = AZStd::unordered_map<AZ::EntityId, ReplacementInfo>;
        using NodesById = AZStd::unordered_map<AZ::EntityId, ScriptCanvas::Node*>;

        AZ::Outcome<LiveSlotInfo, AZStd::string> ConvertToLiveStateInfo(const ScriptCanvas::Node& node, const ScriptCanvas::Slot& slot) const;
        AZ::Outcome<ScriptCanvas::Node*, AZStd::string> ReplaceLiveNode(ScriptCanvas::Node&, ScriptCanvas::NodeReplacementConfiguration&);
        AZ::Outcome<LiveSlotStates, AZStd::string> GetSlotState(const ScriptCanvas::Node& node) const;
        LiveSlotInfo* FindMatchingSlotState(ScriptCanvas::Node& node, ScriptCanvas::Slot& slot, LiveSlotStates& slotState) const;
        AZ::Outcome<void, AZStd::string> UpdateSlotConnections(ScriptCanvas::Node& node, ScriptCanvas::Slot& slot
            , const ScriptCanvas::NodeReplacementConfiguration& nodeConfig, LiveSlotInfo& slotInfo, const ReplacementInfoByNode& ainfoByOldNode);
        AZ::Outcome<void, AZStd::string> UpdateSlotDatum(ScriptCanvas::Node& node, ScriptCanvas::Slot& slot, LiveSlotInfo& slotInfo);

        enum class FixConnections
        {
            No,
            Yes
        };
        AZ::Outcome<void, AZStd::string> UpdateSlotState(ScriptCanvas::Node& node, ScriptCanvas::Slot& slot
            , const ScriptCanvas::NodeReplacementConfiguration& nodeConfig, LiveSlotStates& slotState
            , const ReplacementInfoByNode& infoByOldNode, FixConnections fixConnections);

        AZ::Outcome<void, AZStd::string> UpdateSlotState
            ( ScriptCanvas::Node& node
            , const ScriptCanvas::NodeReplacementConfiguration& nodeConfig
            , LiveSlotStates& slotState
            , const ReplacementInfoByNode& infoByOldNode, FixConnections fixConnections);

        SCRIPTCANVAS_EDITOR_API void RefreshVariableReferences(const ScriptCanvas::VariableId& variableId) override;

    private:
        AZStd::unordered_map<AZ::EntityId, AZ::EntityId> m_originalIdToNewIds;
        EditorGraphUpgradeMachine m_upgradeSM;
        AZStd::unordered_map<AzToolsFramework::ToastId, AZ::EntityId> m_toastNodeIds;
        bool m_allowVersionUpdate = false;
        AZStd::unordered_set< AZ::EntityId > m_queuedConvertingNodes;
        AZStd::unordered_set< AZ::EntityId > m_convertingNodes;
        AZStd::unordered_multimap< AZ::EntityId, ScriptCanvas::SlotId > m_versionedSlots;
        AZStd::unordered_set< AZStd::string > m_updateStrings;

        AZ::u32 m_variableCounter;
        AZ::EntityId m_wrapperNodeDropTarget;

        VariableComboBoxDataModel m_variableDataModel;

        WrappedNodeGroupingMap m_wrappedNodeGroupings;
        AZStd::vector< AZ::EntityId > m_lastGraphCanvasCreationGroup;

        AZ::Entity* m_graphCanvasSceneEntity;

        GraphCanvas::EntitySaveDataContainer::VersionInformation m_graphCanvasSaveVersion;
        AZStd::unordered_map< AZ::EntityId, GraphCanvas::EntitySaveDataContainer* > m_graphCanvasSaveData;

        AZStd::unordered_map< AZ::Crc32, CRCCache > m_crcCacheMap;

        AZStd::unordered_set< GraphCanvas::GraphicsEffectId > m_highlights;

        GraphCanvas::NodeFocusCyclingHelper m_focusHelper;
        GraphStatisticsHelper m_statisticsHelper;
        UndoHelper m_undoHelper;

        bool m_ignoreSaveRequests;

        //! Defaults to true to signal that this graph does not have the GraphCanvas stuff intermingled
        bool m_saveFormatConverted = true;

        SourceHandle m_assetId;
    };
}
