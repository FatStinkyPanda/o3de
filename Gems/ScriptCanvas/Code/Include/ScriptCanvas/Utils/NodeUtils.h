/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <ScriptCanvas/ScriptCanvasAPI.h>

#include <AzCore/Math/Crc.h>

#include <ScriptCanvas/Core/Node.h>

namespace ScriptCanvas
{
    class NodeUtils
    {
    public:
        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructNodeType(const Node* scriptCanvasNode);
        
        // Individual Identifier Methods
        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructEBusIdentifier(ScriptCanvas::EBusBusId ebusIdentifier);
        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructEBusEventSenderIdentifier(ScriptCanvas::EBusBusId ebusIdentifier, const EBusEventId& eventId);
        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructEBusEventSenderOverloadedIdentifier(ScriptCanvas::EBusBusId ebusIdentifier, const EBusEventId& eventId);
        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructEBusEventReceiverIdentifier(ScriptCanvas::EBusBusId ebusIdentifier, const EBusEventId& eventId);
        // \todo examine if this is required
        // static NodeTypeIdentifier ConstructEBusEventReceiverOverloadedIdentifier(const ScriptCanvas::EBusBusId& ebusIdentifier, const EBusEventId& eventId);
        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructFunctionNodeIdentifier(const AZ::Data::AssetId& assetId);
        static NodeTypeIdentifier ConstructEmbeddedFunctionNodeIdentifier(const AZ::Data::AssetId& assetId);

        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructScriptEventIdentifier(ScriptCanvas::EBusBusId busId);
        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructSendScriptEventIdentifier(ScriptCanvas::EBusBusId ebusIdentifier, const EBusEventId& eventId);
        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructScriptEventReceiverIdentifier(ScriptCanvas::EBusBusId ebusIdentifier, const EBusEventId& eventId);
        
        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructCustomNodeIdentifier(const AZ::Uuid& nodeId);
        
        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructMethodNodeIdentifier(AZStd::string_view methodClass, AZStd::string_view methodName, ScriptCanvas::PropertyStatus propertyStatus);
        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructGlobalMethodNodeIdentifier(AZStd::string_view methodName);
        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructMethodOverloadedNodeIdentifier(AZStd::string_view methodName);

        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructGetVariableNodeIdentifier(const VariableId& variableId);
        SCRIPTCANVAS_API static NodeTypeIdentifier ConstructSetVariableNodeIdentifier(const VariableId& variableId);
        static NodeTypeIdentifier ConstructAzEventIdentifier(AzEventIdentifier azEventIdentifier);

        SCRIPTCANVAS_API static void InitializeNode(Node* node, const NodeReplacementConfiguration& config);
    };
}
