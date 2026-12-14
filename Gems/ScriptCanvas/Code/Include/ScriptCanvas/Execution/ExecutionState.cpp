/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/Asset/AssetManager.h>
#include <ScriptCanvas/Asset/RuntimeAsset.h>
#include <ScriptCanvas/Asset/SubgraphInterfaceAsset.h>
#include <ScriptCanvas/Execution/RuntimeComponent.h>
#include <ScriptCanvas/Execution/ExecutionState.h>

namespace ExecutionStateCpp
{
    using namespace ScriptCanvas;

    // The runtime data of the subgraph a translated script names by its source asset id, for its debug symbols: the graph's
    // own (a pure library names itself), one of the dependencies the graph runs with, or one of its required runtime assets,
    // loaded with it (a function can call functions).
    const RuntimeData* FindRuntimeDataForDebug(const RuntimeDataOverrides& overrides, const AZ::Data::AssetId& id)
    {
        for (const RuntimeDataOverrides& dependency : overrides.m_dependencies)
        {
            if (const RuntimeAsset* asset = dependency.m_runtimeAsset.Get())
            {
                if (dependency.m_runtimeAsset.GetId().m_guid == id.m_guid)
                {
                    return &asset->m_runtimeData;
                }
            }

            if (const RuntimeData* found = FindRuntimeDataForDebug(dependency, id))
            {
                return found;
            }
        }

        return nullptr;
    }

    const RuntimeData* FindRuntimeDataForDebug(const RuntimeData& runtimeData, const AZ::Data::AssetId& id)
    {
        for (const auto& requiredAsset : runtimeData.m_requiredAssets)
        {
            if (const RuntimeAsset* asset = requiredAsset.Get())
            {
                if (requiredAsset.GetId().m_guid == id.m_guid)
                {
                    return &asset->m_runtimeData;
                }

                if (const RuntimeData* found = FindRuntimeDataForDebug(asset->m_runtimeData, id))
                {
                    return found;
                }
            }
        }

        return nullptr;
    }
}

namespace ScriptCanvas
{
    ExecutionStateConfig::ExecutionStateConfig(const RuntimeDataOverrides& overrides, ExecutionUserData&& userData)
        : runtimeData(overrides.m_runtimeAsset.Get()->m_runtimeData)
        , overrides(overrides)
        , userData(AZStd::move(userData))
    {}
    
    ExecutionState::ExecutionState(ExecutionStateConfig& config)
        : m_runtimeData(config.runtimeData)
        , m_overrides(config.overrides)
        , m_userData(AZStd::move(config.userData))
    {}

    AZ::Data::AssetId ExecutionState::GetAssetId() const
    {
        return m_overrides.m_runtimeAsset.GetId();
    }

    const Grammar::DebugExecution* ExecutionState::GetDebugSymbolIn(size_t index) const
    {
        return index < m_runtimeData.m_debugMap.m_ins.size()
            ? &(m_runtimeData.m_debugMap.m_ins[index])
            : nullptr;
    }

    const RuntimeData* ExecutionState::FindSubgraphRuntimeDataForDebug(const AZ::Data::AssetId& id) const
    {
        if (GetAssetId().m_guid == id.m_guid)
        {
            return &m_runtimeData;
        }

        if (const RuntimeData* found = ExecutionStateCpp::FindRuntimeDataForDebug(m_overrides, id))
        {
            return found;
        }

        return ExecutionStateCpp::FindRuntimeDataForDebug(m_runtimeData, id);
    }

    const Grammar::DebugExecution* ExecutionState::GetDebugSymbolIn(size_t index, const AZ::Data::AssetId& id) const
    {
        const RuntimeData* runtimeData = FindSubgraphRuntimeDataForDebug(id);
        return runtimeData && index < runtimeData->m_debugMap.m_ins.size()
            ? &(runtimeData->m_debugMap.m_ins[index])
            : nullptr;
    }

    const Grammar::DebugExecution* ExecutionState::GetDebugSymbolOut(size_t index) const
    {
        return index < m_runtimeData.m_debugMap.m_outs.size()
            ? &(m_runtimeData.m_debugMap.m_outs[index])
            : nullptr;
    }

    const Grammar::DebugExecution* ExecutionState::GetDebugSymbolOut(size_t index, const AZ::Data::AssetId& id) const
    {
        const RuntimeData* runtimeData = FindSubgraphRuntimeDataForDebug(id);
        return runtimeData && index < runtimeData->m_debugMap.m_outs.size()
            ? &(runtimeData->m_debugMap.m_outs[index])
            : nullptr;
    }

    const Grammar::DebugExecution* ExecutionState::GetDebugSymbolReturn(size_t index) const
    {
        return index < m_runtimeData.m_debugMap.m_returns.size()
            ? &(m_runtimeData.m_debugMap.m_returns[index])
            : nullptr;
    }

    const Grammar::DebugExecution* ExecutionState::GetDebugSymbolReturn(size_t index, const AZ::Data::AssetId& id) const
    {
        const RuntimeData* runtimeData = FindSubgraphRuntimeDataForDebug(id);
        return runtimeData && index < runtimeData->m_debugMap.m_returns.size()
            ? &(runtimeData->m_debugMap.m_returns[index])
            : nullptr;
    }

    const Grammar::DebugDataSource* ExecutionState::GetDebugSymbolVariableChange(size_t index) const
    {
        return index < m_runtimeData.m_debugMap.m_variables.size()
            ? &(m_runtimeData.m_debugMap.m_variables[index])
            : nullptr;
    }

    const Grammar::DebugDataSource* ExecutionState::GetDebugSymbolVariableChange(size_t index, const AZ::Data::AssetId& id) const
    {
        const RuntimeData* runtimeData = FindSubgraphRuntimeDataForDebug(id);
        return runtimeData && index < runtimeData->m_debugMap.m_variables.size()
            ? &(runtimeData->m_debugMap.m_variables[index])
            : nullptr;
    }

    const RuntimeDataOverrides& ExecutionState::GetRuntimeDataOverrides() const
    {
        return m_overrides;
    }

    const RuntimeData& ExecutionState::GetRuntimeData() const
    {
        return m_runtimeData;
    }

    const ExecutionUserData& ExecutionState::GetUserData() const
    {
        return m_userData;
    }

    ExecutionUserData& ExecutionState::ModUserData() const
    {
        return const_cast<ExecutionUserData&>(m_userData);
    }

    ExecutionStatePtr ExecutionState::SharedFromThis()
    {
        return this;
    }

    ExecutionStateConstPtr ExecutionState::SharedFromThisConst() const
    {
        return this;
    }

    AZStd::string ExecutionState::ToString() const
    {
        return AZStd::string::format("ExecutionState[%p]", this);
    }

    ExecutionStateWeakPtr ExecutionState::WeakFromThis()
    {
        return ExecutionStateWeakPtr(this);
    }

    ExecutionStateWeakConstPtr ExecutionState::WeakFromThisConst() const
    {
        return ExecutionStateWeakConstPtr(this);
    }
}
