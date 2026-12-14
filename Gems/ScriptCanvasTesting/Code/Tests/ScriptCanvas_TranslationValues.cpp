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
#include <AzCore/std/limits.h>
#include <AzCore/std/math.h>
#include <cmath>
#include <AzCore/Script/ScriptSystemBus.h>
#include <ScriptCanvas/Core/Datum.h>
#include <ScriptCanvas/Translation/Configuration.h>
#include <ScriptCanvas/Translation/GraphToLuaUtility.h>

namespace ScriptCanvasTests
{
    // Runs "return <expression>" in the script context graphs run in and reads the result.
    template<typename T>
    void EvaluateInLua(const AZStd::string& expression, T& result)
    {
        AZ::ScriptContext* scriptContext = nullptr;
        AZ::ScriptSystemRequestBus::BroadcastResult(scriptContext, &AZ::ScriptSystemRequests::GetContext, AZ::ScriptContextIds::DefaultScriptContextId);
        ASSERT_NE(nullptr, scriptContext);
        const AZStd::string chunk = AZStd::string::format("function TranslatedValueForTest() return %s end", expression.c_str());
        ASSERT_TRUE(scriptContext->Execute(chunk.c_str())) << expression.c_str();
        AZ::ScriptDataContext global;
        ASSERT_TRUE(scriptContext->FindGlobal("TranslatedValueForTest", global));
        AZ::ScriptDataContext call;
        ASSERT_TRUE(global.Call(0, call));
        ASSERT_TRUE(call.CallExecute()) << expression.c_str();
        ASSERT_EQ(1, call.GetNumResults());
        ASSERT_TRUE(call.ReadResult(0, result)) << expression.c_str();
    }

    AZStd::string TranslatedValue(const ScriptCanvas::Datum& datum)
    {
        return ScriptCanvas::Translation::ToValueString(datum, ScriptCanvas::Translation::Configuration());
    }

    // The Lua expression the translator writes for a value evaluates, in the script context graphs run in, to that value.
    template<typename T>
    void ExpectLuaValueOfDefaultDatum(const char* typeName)
    {
        const ScriptCanvas::Datum datum(ScriptCanvas::Data::FromAZType(azrtti_typeid<T>()), ScriptCanvas::Datum::eOriginality::Original);
        const T* expected = datum.GetAs<T>();
        ASSERT_NE(nullptr, expected) << typeName;
        const AZStd::string expression = TranslatedValue(datum);
        T actual;
        EvaluateInLua(expression, actual);
        EXPECT_TRUE(actual == *expected) << typeName << ": " << expression.c_str();
    }

    template<typename T>
    void ExpectLuaValueOf(const T& value, const char* name)
    {
        const AZStd::string expression = TranslatedValue(ScriptCanvas::Datum(T(value)));
        T actual;
        EvaluateInLua(expression, actual);
        EXPECT_TRUE(actual == value) << name << ": " << expression.c_str();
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

    // Every number the translator writes is exact: values that need all 17 significant digits, very large, very small and
    // denormal values, negative zero, and the non-finite values; and a number stays a Lua float (Lua's integer subtype
    // wraps on overflow).
    TEST_F(ScriptCanvasTestFixture, ToValueString_Numbers_EvaluateExactlyInLua)
    {
        const double values[] = { 0.1 + 0.2, 1e-7, 123456789.123456789, 4294967296.0, -2.5,
            AZStd::numeric_limits<double>::max(), AZStd::numeric_limits<double>::min(), AZStd::numeric_limits<double>::denorm_min(),
            AZStd::numeric_limits<double>::infinity(), -AZStd::numeric_limits<double>::infinity() };
        for (double value : values)
        {
            const AZStd::string expression = TranslatedValue(ScriptCanvas::Datum(value));
            double actual = 0.0;
            EvaluateInLua(expression, actual);
            EXPECT_EQ(value, actual) << expression.c_str();
            AZStd::string type;
            EvaluateInLua(AZStd::string::format("math.type(%s)", expression.c_str()), type);
            EXPECT_EQ(AZStd::string("float"), type) << expression.c_str();
        }

        double negativeZero = 1.0;
        EvaluateInLua(TranslatedValue(ScriptCanvas::Datum(-0.0)), negativeZero);
        EXPECT_EQ(0.0, negativeZero);
        EXPECT_TRUE(std::signbit(negativeZero));

        double notANumber = 0.0;
        EvaluateInLua(TranslatedValue(ScriptCanvas::Datum(AZStd::numeric_limits<double>::quiet_NaN())), notANumber);
        EXPECT_NE(notANumber, notANumber); // NaN is the only value not equal to itself
    }

    // Math values whose components need more than six decimals come back exactly.
    TEST_F(ScriptCanvasTestFixture, ToValueString_MathValues_EvaluateExactlyInLua)
    {
        ExpectLuaValueOf(AZ::Vector2(0.1f, 1e-7f), "Vector2");
        ExpectLuaValueOf(AZ::Vector3(0.1f, 1e-7f, 16777216.0f), "Vector3");
        ExpectLuaValueOf(AZ::Vector4(0.1f, -1e-7f, 3.3333333f, 1e30f), "Vector4");
        ExpectLuaValueOf(AZ::Color(0.1f, 0.2f, 0.3f, 0.123456789f), "Color");
        ExpectLuaValueOf(AZ::Quaternion(0.1f, 0.2f, 0.3f, 0.9273618f), "Quaternion");
        ExpectLuaValueOf(AZ::Plane::CreateFromCoefficients(0.6f, 0.8f, 0.0f, -1e-7f), "Plane");
        ExpectLuaValueOf(AZ::Aabb::CreateFromMinMax(AZ::Vector3(-0.1f, 1e-7f, 2.0f), AZ::Vector3(0.3f, 0.2f, 3.0000001f)), "Aabb");
        ExpectLuaValueOf(AZ::Matrix3x3::CreateFromRows(AZ::Vector3(0.1f, 0.2f, 0.3f), AZ::Vector3(1e-7f, 1.0f, 0.0f), AZ::Vector3(0.0f, 0.0f, 3.3333333f)), "Matrix3x3");
    }
}
