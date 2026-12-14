/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <Source/Framework/ScriptCanvasTestFixture.h>
#include <AzCore/Math/Aabb.h>
#include <AzCore/Math/Color.h>
#include <AzCore/Math/Matrix3x3.h>
#include <AzCore/Math/Matrix4x4.h>
#include <AzCore/Math/Obb.h>
#include <AzCore/Math/Plane.h>
#include <AzCore/Math/Transform.h>
#include <AzCore/Script/ScriptContext.h>
#include <AzCore/Script/ScriptSystemBus.h>
#include <ScriptCanvas/Core/Datum.h>
#include <ScriptCanvas/Translation/Configuration.h>
#include <ScriptCanvas/Translation/GraphToLuaUtility.h>

namespace ScriptCanvasTests
{
    // The Lua expression the translator writes for a value evaluates, in the script context graphs run in, to that value.
    template<typename T>
    void ExpectLuaValueOfDefaultDatum(const char* typeName)
    {
        AZ::ScriptContext* scriptContext = nullptr;
        AZ::ScriptSystemRequestBus::BroadcastResult(scriptContext, &AZ::ScriptSystemRequests::GetContext, AZ::ScriptContextIds::DefaultScriptContextId);
        ASSERT_NE(nullptr, scriptContext);

        const ScriptCanvas::Datum datum(ScriptCanvas::Data::FromAZType(azrtti_typeid<T>()), ScriptCanvas::Datum::eOriginality::Original);
        const T* expected = datum.GetAs<T>();
        ASSERT_NE(nullptr, expected) << typeName;

        const AZStd::string expression = ScriptCanvas::Translation::ToValueString(datum, ScriptCanvas::Translation::Configuration());
        const AZStd::string chunk = AZStd::string::format("function TranslatedValueForTest() return %s end", expression.c_str());
        ASSERT_TRUE(scriptContext->Execute(chunk.c_str())) << typeName << ": " << expression.c_str();

        AZ::ScriptDataContext global;
        ASSERT_TRUE(scriptContext->FindGlobal("TranslatedValueForTest", global)) << typeName;
        AZ::ScriptDataContext call;
        ASSERT_TRUE(global.Call(0, call)) << typeName;
        ASSERT_TRUE(call.CallExecute()) << typeName;
        ASSERT_EQ(1, call.GetNumResults()) << typeName;
        T actual;
        ASSERT_TRUE(call.ReadResult(0, actual)) << typeName;
        EXPECT_TRUE(actual == *expected) << typeName << ": " << expression.c_str();
    }

    TEST_F(ScriptCanvasTestFixture, ToValueString_DefaultValues_EvaluateToTheDefaultInLua)
    {
        ExpectLuaValueOfDefaultDatum<AZ::Aabb>("Aabb");
        ExpectLuaValueOfDefaultDatum<AZ::Color>("Color");
        ExpectLuaValueOfDefaultDatum<AZ::Matrix3x3>("Matrix3x3");
        ExpectLuaValueOfDefaultDatum<AZ::Matrix4x4>("Matrix4x4");
        ExpectLuaValueOfDefaultDatum<AZ::Obb>("Obb");
        ExpectLuaValueOfDefaultDatum<AZ::Plane>("Plane");
        ExpectLuaValueOfDefaultDatum<AZ::Quaternion>("Quaternion");
        ExpectLuaValueOfDefaultDatum<AZ::Transform>("Transform");
        ExpectLuaValueOfDefaultDatum<AZ::Vector2>("Vector2");
        ExpectLuaValueOfDefaultDatum<AZ::Vector3>("Vector3");
        ExpectLuaValueOfDefaultDatum<AZ::Vector4>("Vector4");
    }
}
