/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/PlatformIncl.h>
#include <AzCore/Script/ScriptContext.h>
#include <AzCore/Script/lua/lua.h>
#include <AzCore/UnitTest/TestTypes.h>
#include <AzCore/std/string/string.h>

#include <cstdio>

namespace UnitTest
{
    using namespace AZ;

    class ScriptContextWinAPITest
        : public LeakDetectionFixture
    {
    };

    // Loading a C module that is not a valid DLL reports the system's text for the error (lua's own behaviour, which
    // O3DE's former lua patch replaced with "system error <code>"). Known answer: the text FormatMessageA gives for
    // ERROR_BAD_EXE_FORMAT, the error LoadLibrary reports for a file that is not an executable image.
    TEST_F(ScriptContextWinAPITest, RequireInvalidCModule_ReportsSystemErrorText)
    {
        char tempDir[MAX_PATH] = {};
        ASSERT_NE(0u, GetTempPathA(MAX_PATH, tempDir));
        const AZStd::string modulePath = AZStd::string(tempDir) + "o3de_lua_not_a_dll.dll";
        FILE* file = nullptr;
        ASSERT_EQ(0, fopen_s(&file, modulePath.c_str(), "wb"));
        fputs("not an executable image", file);
        fclose(file);

        char expected[256] = {};
        ASSERT_NE(0u, FormatMessageA(FORMAT_MESSAGE_IGNORE_INSERTS | FORMAT_MESSAGE_FROM_SYSTEM, nullptr,
            ERROR_BAD_EXE_FORMAT, 0, expected, sizeof(expected), nullptr));

        ScriptContext script;
        lua_State* lua = script.NativeContext();
        AZStd::string cpath = AZStd::string(tempDir) + "?.dll";
        lua_getglobal(lua, "package");
        lua_pushstring(lua, cpath.c_str());
        lua_setfield(lua, -2, "cpath");
        lua_pop(lua, 1);
        lua_getglobal(lua, "require");
        lua_pushstring(lua, "o3de_lua_not_a_dll");
        EXPECT_NE(LUA_OK, lua_pcall(lua, 1, 1, 0));
        const AZStd::string message = lua_tostring(lua, -1) ? lua_tostring(lua, -1) : "";
        lua_pop(lua, 1);
        remove(modulePath.c_str());

        EXPECT_NE(AZStd::string::npos, message.find(expected)) << message.c_str();
        EXPECT_EQ(AZStd::string::npos, message.find("system error")) << message.c_str();
        EXPECT_EQ(0, lua_gettop(lua));
    }
} // namespace UnitTest
