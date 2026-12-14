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
  
TEST_F(ScriptCanvasTestFixture, StringNodes)
{
    RunUnitTestGraph("LY_SC_UnitTest_StringNodes", ExecutionMode::Interpreted);
}

// The Unit Testing nodes take the execution state as their first argument. Running a graph that uses them, with no trace
// suppression, raises no error and no assert: the debug symbol of that argument has no Lua reader by design.
TEST_F(ScriptCanvasTestFixture, StringNodes_ExecutionStateArgumentDebugSymbols_NoErrorOrAssert)
{
    RunUnitTestGraphWithoutTraceSuppression("LY_SC_UnitTest_StringNodes", ExecutionMode::Interpreted);
}
