/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <Source/Framework/ScriptCanvasTestFixture.h>
#include <Source/Framework/ScriptCanvasTestUtilities.h>
#include <AzCore/IO/FileIO.h>
#include <AzCore/std/containers/unordered_set.h>
#include <ScriptCanvas/Components/EditorGraph.h>
#include <ScriptCanvas/Core/GraphSerialization.h>
#include <ScriptCanvas/Grammar/AbstractCodeModel.h>
#include <ScriptCanvas/Grammar/PrimitivesExecution.h>

namespace ScriptCanvasTests
{
    // How the parsed model's outputs of node slots got their datum, counted over the graphs checked.
    struct SlotOutputCounts
    {
        size_t m_graphs = 0;
        size_t m_fromSlotDatum = 0;  // the slot has a typed datum: the output holds a copy of it
        size_t m_fromSlotType = 0;   // otherwise: a new datum of the slot's type
    };

    // Every output that a node slot produced for an execution (its variable's source is that execution and that slot)
    // gets its datum from the slot: a copy of the slot's own datum when the slot has one with a valid type, otherwise a
    // new datum of the slot's data type, with no label.
    void CheckSlotOutputs(const ScriptCanvas::Grammar::ExecutionTreeConstPtr& root, SlotOutputCounts& counts, const AZStd::string& graphPath)
    {
        using namespace ScriptCanvas::Grammar;

        AZStd::vector<ExecutionTreeConstPtr> pending{ root };
        AZStd::unordered_set<const ExecutionTree*> visited;
        while (!pending.empty())
        {
            const ExecutionTreeConstPtr execution = pending.back();
            pending.pop_back();
            if (!execution || !visited.insert(execution.get()).second)
            {
                continue;
            }

            auto check = [&](const ScriptCanvas::Slot* slot, const OutputAssignmentConstPtr& output)
            {
                if (!slot || !output || !output->m_source)
                {
                    return;
                }

                const VariableConstPtr& variable = output->m_source;
                if (variable->m_source.get() != execution.get() || variable->m_sourceSlotId != slot->GetId())
                {
                    return; // not this slot's own output (e.g. an assignment straight to another variable)
                }

                const ScriptCanvas::Datum* slotDatum = slot->FindDatum();
                if (slotDatum && slotDatum->GetType().IsValid())
                {
                    ++counts.m_fromSlotDatum;
                    EXPECT_EQ(slotDatum->GetType(), variable->m_datum.GetType()) << graphPath.c_str() << " slot " << slot->GetName().c_str();
                    EXPECT_EQ(slotDatum->GetLabel(), variable->m_datum.GetLabel()) << graphPath.c_str() << " slot " << slot->GetName().c_str();
                }
                else
                {
                    ++counts.m_fromSlotType;
                    EXPECT_EQ(slot->GetDataType(), variable->m_datum.GetType()) << graphPath.c_str() << " slot " << slot->GetName().c_str();
                    EXPECT_TRUE(variable->m_datum.GetLabel().empty()) << graphPath.c_str() << " slot " << slot->GetName().c_str();
                }
            };

            // the outputs handed to the next executions, and the values this execution returns
            for (size_t childIndex = 0; childIndex < execution->GetChildrenCount(); ++childIndex)
            {
                const ExecutionChild& child = execution->GetChild(childIndex);
                for (const auto& [slot, output] : child.m_output)
                {
                    check(slot, output);
                }

                pending.push_back(child.m_execution);
            }

            for (size_t returnIndex = 0; returnIndex < execution->GetReturnValueCount(); ++returnIndex)
            {
                const auto& [slot, returnValue] = execution->GetReturnValue(returnIndex);
                check(slot, returnValue);
            }
        }
    }

    TEST_F(ScriptCanvasTestFixture, AbstractCodeModel_UnitTestGraphs_SlotOutputsTakeTheirDatumFromTheSlot)
    {
        using namespace ScriptCanvas;

        AZ::IO::FileIOBase* fileIO = AZ::IO::FileIOBase::GetInstance();
        ASSERT_NE(fileIO, nullptr);
        AZStd::vector<AZStd::string> graphPaths;
        fileIO->FindFiles(GetUnitTestDirPathRelative(), "*.scriptcanvas", [&graphPaths](const char* path)
        {
            graphPaths.emplace_back(path);
            return true;
        });
        ASSERT_FALSE(graphPaths.empty());
        AZStd::sort(graphPaths.begin(), graphPaths.end());

        SlotOutputCounts counts;
        for (const AZStd::string& graphPath : graphPaths)
        {
            // Loaded as the asset builder loads a graph it compiles (ScriptCanvasBuilderWorker.cpp, keeping the entity ids).
            auto result = ScriptCanvasEditor::LoadFromFile(graphPath, MakeInternalGraphEntitiesUnique::No);
            EXPECT_TRUE(result.m_isSuccess) << graphPath.c_str();
            if (!result.m_isSuccess)
            {
                continue;
            }

            Grammar::Request request;
            request.graph = result.m_handle.Mod();
            request.name = GetGraphNameFromPath(graphPath);
            request.path = graphPath;
            auto source = Grammar::Source::Construct(request);
            EXPECT_TRUE(source.IsSuccess()) << graphPath.c_str();
            if (!source.IsSuccess())
            {
                continue;
            }

            // Some unit test graphs are made to fail parsing; their model is still built and checked.
            AZ_TEST_START_TRACE_SUPPRESSION;
            const Grammar::AbstractCodeModelConstPtr model = Grammar::AbstractCodeModel::Parse(source.GetValue());
            AZ_TEST_STOP_TRACE_SUPPRESSION_NO_COUNT;
            ASSERT_TRUE(model) << graphPath.c_str();

            ++counts.m_graphs;
            for (const auto& root : model->GetAllExecutionRoots())
            {
                CheckSlotOutputs(root, counts, graphPath);
            }
        }

        EXPECT_EQ(counts.m_graphs, graphPaths.size());
        // Both ways of making an output occur in the unit test graphs.
        EXPECT_GT(counts.m_fromSlotDatum, 0);
        EXPECT_GT(counts.m_fromSlotType, 0);
        printf("graphs %zu, slot outputs from the slot's datum %zu, from the slot's type %zu\n",
            counts.m_graphs, counts.m_fromSlotDatum, counts.m_fromSlotType);
    }
}
