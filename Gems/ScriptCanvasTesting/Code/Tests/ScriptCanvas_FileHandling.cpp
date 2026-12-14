/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <Source/Framework/ScriptCanvasTestFixture.h>
#include <Source/Framework/ScriptCanvasTestNodes.h>
#include <Source/Framework/ScriptCanvasTestUtilities.h>
#include <ScriptCanvas/Components/EditorGraph.h>
#include <ScriptCanvas/Core/GraphSerialization.h>
#include <AzTest/Utils.h>
#include <AzCore/Utils/Utils.h>
#include <ScriptCanvas/Debugger/StatusBus.h>
#include <ScriptCanvas/Debugger/ValidationEvents/ParsingValidation/ParsingValidationIds.h>

namespace ScriptCanvasTests
{
    struct EntityIdComparer
    {
        bool operator()(AZ::EntityId lhs, AZ::EntityId rhs)
        {
            return lhs < rhs;
        }
    };

    void PopulateEntityIdsFromFile(AZStd::set<AZ::EntityId, EntityIdComparer>& sortedEntityIds, const char* fileName, bool makeEntityIdsUnique)
    {
        using namespace ScriptCanvas;
        AZ::IO::FixedMaxPath filePath = ScriptCanvasTests::GetUnitTestDirPathRelative();
        filePath /= fileName;
        auto result = ScriptCanvasEditor::LoadFromFile
        (filePath.c_str()
            , makeEntityIdsUnique
            ? MakeInternalGraphEntitiesUnique::Yes
            : MakeInternalGraphEntitiesUnique::No);

        EXPECT_TRUE(result.m_isSuccess);
        if (result.m_isSuccess)
        {
            const ScriptCanvas::GraphData* graphData = result.m_handle.Get()->GetGraphDataConst();
            for (auto& entityNode : graphData->m_nodes)
            {
                sortedEntityIds.insert(entityNode->GetId());
            }
        }
    }

    TEST_F(ScriptCanvasTestFixture, LoadFromString_MultipleTimes_NotMakeEntityIdsUnique_EntityIdsMatchSourceString)
    {
        // This uses a different file extension, so it won't get processed by asset processor. This file is only intended to be used for these tests.
        AZStd::set<AZ::EntityId, EntityIdComparer> sortedEntityIds;
        PopulateEntityIdsFromFile(sortedEntityIds, "SC_UnitTest_MultipleCanvasEntities.sctestfile", /*makeEntityIdsUnique*/ false);

        EXPECT_THAT(
            sortedEntityIds,
            ::testing::ElementsAre(
                AZ::EntityId(599577287851), AZ::EntityId(1501520420011), AZ::EntityId(2231664860331), AZ::EntityId(2747060935851)));
    }

    TEST_F(ScriptCanvasTestFixture, LoadFromString_MultipleTimes_makeEntityIdsUnique_EntityIdsAreUnique)
    {
        AZStd::set<AZ::EntityId, EntityIdComparer> sortedEntityIdsFirst;
        PopulateEntityIdsFromFile(sortedEntityIdsFirst, "SC_UnitTest_MultipleCanvasEntities.sctestfile", /*makeEntityIdsUnique*/ true);

        AZStd::set<AZ::EntityId, EntityIdComparer> sortedEntityIdsSecond;
        PopulateEntityIdsFromFile(sortedEntityIdsSecond, "SC_UnitTest_MultipleCanvasEntities.sctestfile", /*makeEntityIdsUnique*/ true);

        EXPECT_THAT(sortedEntityIdsFirst, ::testing::Not(::testing::ElementsAreArray(sortedEntityIdsSecond)));
    }

    // HelloWorld has one method node, Unit Testing's Mark Complete (execution state, report). The copy written here names
    // another method instead, as a graph saved before that method changed would: the node keeps its saved slots.
    AZStd::string WriteHelloWorldWithMethod(const AZ::Test::ScopedAutoTempDirectory& temporaryDirectory, const char* methodName)
    {
        const AZStd::string sourcePath =
            AZStd::string::format("%s/LY_SC_UnitTest_HelloWorld.scriptcanvas", ScriptCanvasTests::GetUnitTestDirPathRelative());
        auto readResult = AZ::Utils::ReadFile<AZStd::string>(sourcePath);
        EXPECT_TRUE(readResult.IsSuccess());
        AZStd::string text = readResult.TakeValue();

        const AZStd::string savedMethod = "\"methodName\": \"Mark Complete\"";
        const size_t position = text.find(savedMethod);
        EXPECT_NE(AZStd::string::npos, position);
        EXPECT_EQ(AZStd::string::npos, text.find(savedMethod, position + 1)); // the only method node
        text.replace(position, savedMethod.size(), AZStd::string::format("\"methodName\": \"%s\"", methodName));

        const AZStd::string copyPath = (AZ::IO::Path(temporaryDirectory.GetDirectory()) / "HelloWorldCopy.scriptcanvas").Native();
        EXPECT_TRUE(AZ::Utils::WriteFile(text, copyPath).IsSuccess());
        return copyPath;
    }

    size_t CountNodeOutOfDate(const AZStd::string& graphPath)
    {
        auto result = ScriptCanvasEditor::LoadFromFile(graphPath, ScriptCanvas::MakeInternalGraphEntitiesUnique::Yes);
        EXPECT_TRUE(result.m_isSuccess);
        if (!result.m_isSuccess)
        {
            return 0;
        }

        ScriptCanvas::ValidationResults validationResults;
        result.m_handle.Mod()->ValidateGraph(validationResults);
        return AZStd::count_if(validationResults.GetEvents().begin(), validationResults.GetEvents().end(), [](const auto& validationEvent)
        {
            return validationEvent->GetIdCrc() == ScriptCanvas::NodeCompatiliblity::ParsingValidationIds::NodeOutOfDateCrc;
        });
    }

    TEST_F(ScriptCanvasTestFixture, LoadFromFile_MethodNodeWhoseMethodTakesOtherArguments_IsOutOfDate)
    {
        AZ::Test::ScopedAutoTempDirectory temporaryDirectory;

        // Expect True takes a Boolean that Mark Complete did not: the node's slots no longer match its method
        const AZStd::string graphPath = WriteHelloWorldWithMethod(temporaryDirectory, "Expect True");
        AZ_TEST_START_TRACE_SUPPRESSION;
        EXPECT_EQ(1, CountNodeOutOfDate(graphPath));
        AZ_TEST_STOP_TRACE_SUPPRESSION(1); // "Script Canvas parsing failed"
    }

    TEST_F(ScriptCanvasTestFixture, LoadFromFile_MethodNodeWhoseMethodTakesTheSameArguments_IsNotOutOfDate)
    {
        AZ::Test::ScopedAutoTempDirectory temporaryDirectory;

        // Add Failure takes what Mark Complete takes (execution state, report)
        const AZStd::string graphPath = WriteHelloWorldWithMethod(temporaryDirectory, "Add Failure");
        AZ_TEST_START_TRACE_SUPPRESSION;
        EXPECT_EQ(0, CountNodeOutOfDate(graphPath));
        AZ_TEST_STOP_TRACE_SUPPRESSION(0);
    }

} // namespace UnitTest
