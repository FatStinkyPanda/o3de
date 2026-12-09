/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <ScriptCanvas/ScriptCanvasEditorAPI.h>

#include <AzCore/Component/Component.h>
#include <AzCore/std/containers/unordered_map.h>

#include <GraphCanvas/Components/Nodes/NodeBus.h>

#include <Editor/Include/ScriptCanvas/GraphCanvas/MappingBus.h>
#include <ScriptCanvas/Core/NodeBus.h>

namespace ScriptCanvasEditor
{
    class SceneMemberMappingComponent
        : public AZ::Component
        , public SceneMemberMappingRequestBus::Handler
        , public SceneMemberMappingConfigurationRequestBus::Handler
        , public GraphCanvas::NodeNotificationBus::Handler
    {
    public:
        AZ_COMPONENT(SceneMemberMappingComponent, "{145667DE-EBD6-4EC5-B630-7C9B1A5ACFF0}");
        SCRIPTCANVAS_EDITOR_API static void Reflect(AZ::ReflectContext* context);

        SceneMemberMappingComponent() = default;
        SceneMemberMappingComponent(const AZ::EntityId& sourceId);
        ~SceneMemberMappingComponent() = default;

        SCRIPTCANVAS_EDITOR_API void Activate() override;
        SCRIPTCANVAS_EDITOR_API void Deactivate() override;

        // SceneMemberMappingConfigurationRequestBus
        SCRIPTCANVAS_EDITOR_API void ConfigureMapping(const AZ::EntityId& scriptCanvasMemberId) override;
        ////

        // SceneMemberMappingRequestBus
        SCRIPTCANVAS_EDITOR_API AZ::EntityId GetGraphCanvasEntityId() const override;
        ////

        // NodeNotificationBus
        SCRIPTCANVAS_EDITOR_API void OnBatchedConnectionManipulationBegin() override;
        SCRIPTCANVAS_EDITOR_API void OnBatchedConnectionManipulationEnd() override;
        ////

    private:

        AZ::EntityId m_sourceId;
    };

    class SlotMappingComponent
        : public AZ::Component
        , public GraphCanvas::NodeNotificationBus::Handler
        , public SlotMappingRequestBus::MultiHandler
        , public ScriptCanvas::NodeNotificationsBus::Handler
        , public SceneMemberMappingConfigurationRequestBus::Handler
    {
    public:
        AZ_COMPONENT(SlotMappingComponent, "{94DBC04C-964D-46A0-AD66-6A779FE4DC61}");
        
        SCRIPTCANVAS_EDITOR_API static void Reflect(AZ::ReflectContext* context);
        
        SlotMappingComponent() = default;
        SlotMappingComponent(const AZ::EntityId& sourceId);
        ~SlotMappingComponent() = default;
        
        SCRIPTCANVAS_EDITOR_API void Activate() override;
        SCRIPTCANVAS_EDITOR_API void Deactivate() override;
        
        // GraphCanvas::NodeNotificationBus
        SCRIPTCANVAS_EDITOR_API void OnAddedToScene(const AZ::EntityId&) override;
        
        SCRIPTCANVAS_EDITOR_API void OnSlotAddedToNode(const AZ::EntityId& slotId) override;
        SCRIPTCANVAS_EDITOR_API void OnSlotRemovedFromNode(const AZ::EntityId& slotId) override;
        ////
        
        // ScriptCanvasSlotRemappingBus
        SCRIPTCANVAS_EDITOR_API AZ::EntityId MapToGraphCanvasId(const ScriptCanvas::SlotId& slotId) override;
        ////

        // ScriptCanvas::NodeNotificationBus::Handler
        SCRIPTCANVAS_EDITOR_API void OnSlotRenamed(const ScriptCanvas::SlotId& slotId, AZStd::string_view newName) override;
        SCRIPTCANVAS_EDITOR_API void OnSlotDisplayTypeChanged(const ScriptCanvas::SlotId& slotId, const ScriptCanvas::Data::Type& slotType) override;
        ////

        // SceneMemberMappingConfigurationRequestBus
        SCRIPTCANVAS_EDITOR_API void ConfigureMapping(const AZ::EntityId& scriptCanvasMemberId) override;
        ////
        
    private:

        AZ::EntityId m_sourceId;
        AZStd::unordered_map< ScriptCanvas::SlotId, AZ::EntityId > m_slotMapping;

        AZStd::unordered_set< ScriptCanvas::SlotId > m_ignoreRenameSlots;
    };    
}
