/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <Source/Framework/ScriptCanvasTestFixture.h>
#include <Source/Framework/ScriptCanvasTestUtilities.h>

using namespace ScriptCanvasTests;
using namespace ScriptCanvas; 

TEST_F(ScriptCanvasTestFixture, AZStdArray)
{
    RunUnitTestGraph("LY_SC_UnitTest_AZStdArray", ExecutionMode::Interpreted);
}

TEST_F(ScriptCanvasTestFixture, ForEachNode)
{
    RunUnitTestGraph("LY_SC_UnitTest_ForEachNode", ExecutionMode::Interpreted);
}

TEST_F(ScriptCanvasTestFixture, MapContainerStringVec3)
{
    RunUnitTestGraph("LY_SC_UnitTest_MapContainerStringVec3", ExecutionMode::Interpreted);
}

TEST_F(ScriptCanvasTestFixture, VectorContainerVector3)
{
    RunUnitTestGraph("LY_SC_UnitTest_VectorContainerVector3", ExecutionMode::Interpreted);
}

// The debugger reads each traced input and output back from the Lua stack. Container values are behavior context objects:
// each one it records carries the container's type and its text ("(address) value").
TEST_F(ScriptCanvasTestFixture, VectorContainerVector3_TracedRun_DebuggerRecordsObjectValues)
{
    SignalDataRecorder recorder;
    RunUnitTestGraph("LY_SC_UnitTest_VectorContainerVector3", ExecutionMode::Interpreted);

    size_t objects = 0, values = 0, empty = 0;
    for (const DatumValue& value : recorder.m_values)
    {
        if (!value.m_behaviorContextObjectType.IsNull())
        {
            ++objects;
            EXPECT_EQ(Data::eType::String, value.m_datum.GetType().GetType());
        }
        else if (value.m_datum.GetType().IsValid())
        {
            ++values;
        }
        else
        {
            ++empty;
        }
    }
    printf("recorded %zu: objects %zu, values %zu, empty %zu\n", recorder.m_values.size(), objects, values, empty);
    EXPECT_GT(objects, 0);
}
