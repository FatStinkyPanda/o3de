/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <ScriptCanvas/ScriptCanvasAPI.h>

#include <AzCore/Component/Component.h>
#include <AzCore/std/containers/unordered_map.h>

#include <ScriptCanvas/Execution/ExecutionBus.h>
#include <ScriptCanvas/Variable/VariableBus.h>
#include <ScriptCanvas/Variable/VariableData.h>
#include <ScriptCanvas/Core/GraphBus.h>

namespace ScriptCanvas
{
    // Implements methods to add/remove/find Script Canvas Data objects associated with the Script Canvas graph
    // The VariableRequestBus is address by VariableId
    // The VariableGraphIequestBus bus is addressed using the UniqueId of the ScriptCanvas Graph Component at runtime and editor time
    // (NOTE: this is not the EntityId that the Graph is attached to, but an ID that is tied only to the Graph Component)
    // In addition at Editor time the VariableGraphRequestBus can be address using the EntityId that this component is attached.
    class GraphVariableManagerComponent
        : public AZ::Component
        , protected GraphConfigurationNotificationBus::Handler
        , protected GraphVariableManagerRequestBus::Handler
        , protected VariableRequestBus::MultiHandler
    {
    public:
        AZ_COMPONENT(GraphVariableManagerComponent, "{825DC28D-667D-43D0-AF11-73681351DD2F}");

        static void Reflect(AZ::ReflectContext* context);

        SCRIPTCANVAS_API GraphVariableManagerComponent();
        SCRIPTCANVAS_API GraphVariableManagerComponent(ScriptCanvasId scriptCanvasId);
        SCRIPTCANVAS_API ~GraphVariableManagerComponent() override;

        SCRIPTCANVAS_API void Init() override;
        SCRIPTCANVAS_API void Activate() override;
        SCRIPTCANVAS_API void Deactivate() override;

        // GraphConfigurationNotificationBus
        SCRIPTCANVAS_API void ConfigureScriptCanvasId(const ScriptCanvasId& scriptCanvasId) override;
        ////

        ScriptCanvasId GetScriptCanvasId() const { return m_scriptCanvasId; }

        //// VariableRequestBus
        SCRIPTCANVAS_API GraphVariable* GetVariable() override;
        const GraphVariable* GetVariableConst() const override { return const_cast<GraphVariableManagerComponent*>(this)->GetVariable(); }

        SCRIPTCANVAS_API Data::Type GetType() const override;
        SCRIPTCANVAS_API AZStd::string_view GetName() const override;
        SCRIPTCANVAS_API AZ::Outcome<void, AZStd::string> RenameVariable(AZStd::string_view newVarName) override;

        //// GraphVariableManagerRequestBus
        SCRIPTCANVAS_API AZ::Outcome<VariableId, AZStd::string> CloneVariable(const GraphVariable& variableConfiguration) override;
        SCRIPTCANVAS_API AZ::Outcome<VariableId, AZStd::string> RemapVariable(const GraphVariable& variableConfiguration) override;
        SCRIPTCANVAS_API AZ::Outcome<VariableId, AZStd::string> AddVariable(AZStd::string_view name, const Datum& value, bool functionScope) override;
        SCRIPTCANVAS_API AZ::Outcome<VariableId, AZStd::string> AddVariablePair(const AZStd::pair<AZStd::string_view, Datum>& nameValuePair) override;

        SCRIPTCANVAS_API VariableValidationOutcome IsNameValid(AZStd::string_view key) override;

        SCRIPTCANVAS_API bool RemoveVariable(const VariableId& variableId) override;
        SCRIPTCANVAS_API AZStd::size_t RemoveVariableByName(AZStd::string_view variableName) override;

        SCRIPTCANVAS_API GraphVariable* FindVariable(AZStd::string_view propName) override;
        SCRIPTCANVAS_API GraphVariable* FindVariableById(const VariableId& variableId) override;
        SCRIPTCANVAS_API GraphVariable* FindFirstVariableWithType(const Data::Type& dataType, const AZStd::unordered_set< ScriptCanvas::VariableId >& excludedVariableIds) override;

        SCRIPTCANVAS_API Data::Type GetVariableType(const VariableId& variableId) override;
        
        SCRIPTCANVAS_API const GraphVariableMapping* GetVariables() const override;
        SCRIPTCANVAS_API AZStd::string_view GetVariableName(const VariableId&) const override;
        SCRIPTCANVAS_API AZ::Outcome<void, AZStd::string> RenameVariable(const VariableId&, AZStd::string_view) override;

        SCRIPTCANVAS_API bool IsRemappedId(const VariableId& remappedId) const override;
        ////

        SCRIPTCANVAS_API GraphVariableMapping* GetVariables();

        const VariableData* GetVariableDataConst() const override { return &m_variableData; }
        VariableData* GetVariableData() override { return &m_variableData; }
        SCRIPTCANVAS_API void SetVariableData(const VariableData& variableData) override;
        SCRIPTCANVAS_API void DeleteVariableData(const VariableData& variableData) override;

    protected:

        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided)
        {
            provided.push_back(AZ_CRC_CE("ScriptCanvasVariableService"));
        }
        
        void RegisterCopiedVariableRemapping(const VariableId& originalValue, const VariableId& remappedId);
        void UnregisterUncopiedVariableRemapping(const VariableId& remappedId);

        VariableId FindCopiedVariableRemapping(const VariableId& variableId) const;

        VariableData m_variableData;
    private:
        ScriptCanvasId m_scriptCanvasId;

        AZStd::unordered_map< VariableId, VariableId > m_copiedVariableRemapping;
    };
}
