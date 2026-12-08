/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <ScriptCanvas/ScriptCanvasAPI.h>

#include <AzCore/std/smart_ptr/unique_ptr.h>
#include <ScriptCanvas/Core/Node.h>
#include <ScriptCanvas/Core/Nodeable.h>
#include <ScriptCanvas/Core/SlotExecutionMap.h>

namespace AZ
{
    class BehaviorContext;
}

namespace ScriptCanvas
{
    namespace Grammar
    {
        struct Out;
    }

    namespace Nodes
    {
        class NodeableNode
            : public Node
        {
        public:
            static const AZ::Crc32 c_onVariableHandlingGroup;

            AZ_COMPONENT(NodeableNode, "{80351020-5778-491A-B6CA-C78364C19499}", Node);
            static void Reflect(AZ::ReflectContext* reflectContext);

            SCRIPTCANVAS_API AZ::Outcome<DependencyReport, void> GetDependencies() const override;
            
            SCRIPTCANVAS_API AZ::Outcome<AZStd::string, void> GetFunctionCallName(const Slot* /*slot*/) const override;

            SCRIPTCANVAS_API AZ::Outcome<Grammar::LexicalScope, void> GetFunctionCallLexicalScope(const Slot* /*slot*/) const override;

            Nodeable* GetMutableNodeable() const;

            const Nodeable* GetNodeable() const;

            AZ::TypeId GetNodeableType() const;

            SCRIPTCANVAS_API AZStd::vector<const Slot*> GetOnVariableHandlingDataSlots() const override;

            SCRIPTCANVAS_API AZStd::vector<const Slot*> GetOnVariableHandlingExecutionSlots() const override;

            SCRIPTCANVAS_API NodePropertyInterface* GetPropertyInterface(AZ::Crc32 propertyId) override;

            SCRIPTCANVAS_API const SlotExecution::Map* GetSlotExecutionMap() const override;

            SCRIPTCANVAS_API bool IsNodeableNode() const override;            

            Nodeable* ReleaseNodeable();

            SCRIPTCANVAS_API void SetNodeable(AZStd::unique_ptr<Nodeable> nodeable);

            SCRIPTCANVAS_API void SetSlotExecutionMap(SlotExecution::Map&& map);

        protected:
            SCRIPTCANVAS_API virtual void AddOut(const Grammar::Out& out, const AZStd::string& name, const AZStd::string& dataPrefix, bool isLatent, SlotExecution::Outs& outs);
            
            SCRIPTCANVAS_API void ConfigureSlots() override;

            virtual void OnConfigureVisualExtensions() {}

            AZ::Outcome<const AZ::BehaviorClass*, AZStd::string> GetBehaviorContextClass() const;

            ConstSlotsOutcome GetBehaviorContextOutName(const Slot& inSlot) const;

            virtual void RegisterExecutionMap(const AZ::BehaviorContext&) {}          

            AZStd::unique_ptr<Nodeable> m_nodeable;

            SlotExecution::Map m_slotExecutionMap;

        };
    } 
}

