/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <ScriptCanvas/ScriptCanvasAPI.h>

#include "Bus.h"

#include <AzCore/Component/Component.h>
#include <AzCore/Component/TickBus.h>

#include <AzFramework/Entity/EntityContextBus.h>
#include <AzFramework/Network/IRemoteTools.h>

#include <ScriptCanvas/Core/NodeBus.h>

#include "APIArguments.h"
#include "Messages/Notify.h"
#include "Messages/Request.h"

namespace ScriptCanvas
{
    namespace Debugger
    {
        //! The ScriptCanvas debugger component - Game side only
        //! this is the runtime debugger code that directly controls the execution
        //! and provides insight into a running ScriptCanvas graph.
        class ServiceComponent
            : public AZ::Component
            , public Message::RequestVisitor
            , public ExecutionNotificationsBus::Handler
            , public AZ::SystemTickBus::Handler
        {
            using Lock = AZStd::lock_guard<AZStd::recursive_mutex>;

        public:
            AZ_COMPONENT(ServiceComponent, "{794B1BA5-DE13-46C7-9149-74FFB02CB51B}");

            SCRIPTCANVAS_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
            SCRIPTCANVAS_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
            SCRIPTCANVAS_API static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);
            SCRIPTCANVAS_API static void Reflect(AZ::ReflectContext* reflection);

            ServiceComponent() = default;
            ServiceComponent(const ServiceComponent&) = delete;
            ~ServiceComponent() = default;

            //////////////////////////////////////////////////////////////////////////
            // AZ::ServiceComponent
            SCRIPTCANVAS_API void Init() override;
            SCRIPTCANVAS_API void Activate() override;
            SCRIPTCANVAS_API void Deactivate() override;
            //////////////////////////////////////////////////////////////////////////

            //////////////////////////////////////////////////////////////////////////
            // AZ::SystemTickBus::Handler
            SCRIPTCANVAS_API void OnSystemTick() override;
            //////////////////////////////////////////////////////////////////////////

            void OnReceivedMsg(AzFramework::RemoteToolsMessagePointer msg);

            //////////////////////////////////////////////////////////////////////////
            // IRemoteTools handlers
            void RemoteToolsEndpointLeft(const AzFramework::RemoteToolsEndpointInfo& info);
            //////////////////////////////////////////////////////////////////////////

            //////////////////////////////////////////////////////////////////////////
            // ExecutionNotifications
            SCRIPTCANVAS_API void GraphActivated(const GraphActivation&) override;
            SCRIPTCANVAS_API void GraphDeactivated(const GraphDeactivation&) override;
            SCRIPTCANVAS_API bool IsGraphObserved(const AZ::EntityId& entityId, const GraphIdentifier& identifier) override;
            SCRIPTCANVAS_API bool IsVariableObserved(const VariableId& variableId) override;
            SCRIPTCANVAS_API void NodeSignaledOutput(const OutputSignal&) override;
            SCRIPTCANVAS_API void NodeSignaledInput(const InputSignal&) override;
            SCRIPTCANVAS_API void GraphSignaledReturn(const ReturnSignal&) override;
            SCRIPTCANVAS_API void NodeStateUpdated(const NodeStateChange&) override;
            SCRIPTCANVAS_API void RuntimeError(const ExecutionState& executionState, const AZStd::string_view& description) override;
            SCRIPTCANVAS_API void VariableChanged(const VariableChange&) override;
            SCRIPTCANVAS_API void AnnotateNode(const AnnotateNodeSignal&) override;
            //////////////////////////////////////////////////////////////////////////

            bool IsAssetObserved(const AZ::Data::AssetId& assetId) const;

            //////////////////////////////////////////////////////////////////////////
            // Message processing
            SCRIPTCANVAS_API void Visit(Message::AddBreakpointRequest& request) override;
            SCRIPTCANVAS_API void Visit(Message::BreakRequest& request) override;
            SCRIPTCANVAS_API void Visit(Message::ContinueRequest& request) override;
            SCRIPTCANVAS_API void Visit(Message::AddTargetsRequest& request) override;
            SCRIPTCANVAS_API void Visit(Message::RemoveTargetsRequest& request) override;
            SCRIPTCANVAS_API void Visit(Message::StartLoggingRequest& request) override;
            SCRIPTCANVAS_API void Visit(Message::StopLoggingRequest& request) override;
            SCRIPTCANVAS_API void Visit(Message::GetAvailableScriptTargets& request) override;
            SCRIPTCANVAS_API void Visit(Message::GetActiveEntitiesRequest& request) override;
            SCRIPTCANVAS_API void Visit(Message::GetActiveGraphsRequest& request) override;
            SCRIPTCANVAS_API void Visit(Message::RemoveBreakpointRequest& request) override;
            SCRIPTCANVAS_API void Visit(Message::StepOverRequest& request) override;
            //////////////////////////////////////////////////////////////////////////

        protected:
            void SetTargetsObserved(const TargetEntities& targetEntities, bool observedState);

            template<typename t_SignalType, typename t_MessageType>
            void NodeSignalled(const t_SignalType& nodeSignal)
            {
                auto* remoteToolsInterface = AzFramework::RemoteToolsInterface::Get();
                if (m_state == SCDebugState_Interactive)
                {
                    SCRIPT_CANVAS_DEBUGGER_TRACE_SERVER("Interactive: %s", nodeSignal.ToString().data());
                    if (remoteToolsInterface)
                    {
                        remoteToolsInterface->SendRemoteToolsMessage(m_client.m_info, t_MessageType(nodeSignal));
                    }
                    Interact();
                }
                else if (m_state == SCDebugState_InteractOnNext)
                {
                    SCRIPT_CANVAS_DEBUGGER_TRACE_SERVER("IterateOnNext: %s", nodeSignal.ToString().data());
                    if (remoteToolsInterface)
                    {
                        remoteToolsInterface->SendRemoteToolsMessage(m_client.m_info, t_MessageType(nodeSignal));
                    }
                    m_state = SCDebugState_Interactive;
                    Interact();
                }
                else if (m_state == SCDebugState_Attached)
                {
                    const Signal& asSignal(nodeSignal);
                    Breakpoint breakpoint(asSignal.m_endpoint.GetNodeId());

                    if (m_breakpoints.find(breakpoint) != m_breakpoints.end())
                    {
                        SCRIPT_CANVAS_DEBUGGER_TRACE_SERVER("Hit breakpoint: %s", nodeSignal.ToString().data());
                        if (remoteToolsInterface)
                        {
                            remoteToolsInterface->SendRemoteToolsMessage(m_client.m_info, Message::BreakpointHit(breakpoint));
                        }
                        m_state = SCDebugState_Interactive;
                        Interact();
                    }
                    else if (m_client.m_script.m_logExecution)
                    {
                        SCRIPT_CANVAS_DEBUGGER_TRACE_SERVER("Logging Requested: %s", nodeSignal.ToString().data());
                        if (remoteToolsInterface)
                        {
                            remoteToolsInterface->SendRemoteToolsMessage(m_client.m_info, t_MessageType(nodeSignal));
                        }
                    }
                }
                else
                {
                    // \todo performance error/warning on receiving this callback
                }
            }

            void Connect(Target& target);
            Message::Request* FilterMessage(AzFramework::RemoteToolsMessagePointer& msg);
            void Interact();
            bool IsAttached() const;
            void ProcessMessages();

        private:
            enum eSCDebugState
            {
                SCDebugState_Detached = 0,
                SCDebugState_Attached,
                SCDebugState_Interactive,
                SCDebugState_InteractOnNext,
                SCDebugState_Detaching
            };

            void DisconnectFromClient();

            void RefreshActiveEntityStatus();
            void RefreshActiveGraphStatus();

            AZStd::recursive_mutex m_mutex;
            Target m_self;
            Target m_client;

            AzFramework::EntityContextId m_contextId;

            AZStd::atomic_uint m_state;
            AZStd::unordered_set<Breakpoint> m_breakpoints;

            bool m_activeGraphStatusDirty;
            ActiveGraphStatusMap m_activeGraphs;

            bool m_activeEntityStatusDirty;
            ActiveEntityStatusMap m_activeEntities;

            AZStd::recursive_mutex m_msgMutex;
            AzFramework::RemoteToolsMessageQueue m_msgQueue;
            AzFramework::IRemoteTools* m_remoteTools = nullptr;
            AzFramework::RemoteToolsEndpointStatusEvent::Handler m_endpointLeftEventHandler;
        };
    } // namespace Debugger
} // namespace ScriptCanvas
