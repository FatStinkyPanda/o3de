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

#include <GraphCanvas/Components/Nodes/NodeBus.h>

#include <ScriptCanvas/Core/NodeBus.h>
#include <Editor/Include/ScriptCanvas/GraphCanvas/NodeDescriptorBus.h>

namespace AZ
{
    class ReflectContext;
}

namespace ScriptCanvasEditor
{
    class NodeDescriptorComponent
        : public AZ::Component
        , public GraphCanvas::NodeNotificationBus::Handler
        , public ScriptCanvas::NodeNotificationsBus::Handler
        , public NodeDescriptorRequestBus::Handler
    {
    public:
        AZ_COMPONENT(NodeDescriptorComponent, "{C775A98E-D64E-457F-8ABA-B34CBAD10905}");
        SCRIPTCANVAS_EDITOR_API static void Reflect(AZ::ReflectContext* reflect);

        SCRIPTCANVAS_EDITOR_API NodeDescriptorComponent();
        SCRIPTCANVAS_EDITOR_API NodeDescriptorComponent(NodeDescriptorType descriptorType);

        ~NodeDescriptorComponent() override = default;

        // Component
        SCRIPTCANVAS_EDITOR_API void Init() override;
        void Activate() override;
        void Deactivate() override;
        ////

        // NodeDescriptorBus::Handler
        NodeDescriptorType GetType() const override { return m_nodeDescriptorType; }
        NodeDescriptorComponent* GetDescriptorComponent() override { return this; }
        ////

        // GraphCanvas::NodeNotificationBus
        SCRIPTCANVAS_EDITOR_API void OnAddedToScene(const AZ::EntityId& sceneId) override final;
        SCRIPTCANVAS_EDITOR_API void OnNodeDisabled() override;
        SCRIPTCANVAS_EDITOR_API void OnNodeEnabled() override;
        ////

    protected:

        virtual void OnAddedToGraphCanvasGraph(const GraphCanvas::GraphId& graphId, const AZ::EntityId& scriptCanvasNodeId);
        SCRIPTCANVAS_EDITOR_API virtual AZ::EntityId FindScriptCanvasNodeId() const;

    private:

        NodeDescriptorType m_nodeDescriptorType;
    };
}
