/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/RTTI/BehaviorContextUtilities.h>
#include <AzCore/Math/MathReflection.h>
#include <AzCore/RTTI/BehaviorContext.h>
#include <AzCore/Script/ScriptContext.h>
#include <AzCore/StringFunc/StringFunc.h>
#include <AzCore/UnitTest/TestTypes.h>
#include <AzCore/std/containers/vector.h>
#include <AzCore/std/string/conversions.h>
#include <AzCore/std/string/string.h>

namespace UnitTest
{
    namespace
    {
        // The implementation of AZ::ReplaceCppArtifacts before its single-locale rewrite, kept verbatim as the reference
        // the current implementation must match on every input.
        AZStd::string ReferenceReplaceCppArtifacts(AZStd::string_view sourceName)
        {
            using namespace AZ::StringFunc;

            AZStd::string newName = sourceName;

            Replace(newName, "AZStd::", "", true);
            Replace(newName, "allocator", "", true);

            Replace(newName, "*", "Ptr", true);
            Replace(newName, "&", "Ref", true);
            Replace(newName, "<", "_", true);
            Replace(newName, ">", "", true);
            Replace(newName, ",", "_", true);
            Replace(newName, "::", "_", true);

            AZStd::erase_if(newName, [](AZStd::string::value_type ch) {
                return !AZStd::is_alnum(ch) && ch != '_';
                });

            if (newName != sourceName)
            {
                while (!newName.empty() && newName.at(newName.length() - 1) == '_')
                {
                    newName.pop_back();
                }
            }
            return newName;
        }

        // Deterministic generator (no dependency on the platform's rand()).
        class SplitMix64
        {
        public:
            explicit SplitMix64(AZ::u64 seed) : m_state(seed) {}
            AZ::u64 Next()
            {
                AZ::u64 z = (m_state += 0x9E3779B97F4A7C15ull);
                z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
                z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
                return z ^ (z >> 31);
            }
        private:
            AZ::u64 m_state;
        };
    }

    using ReplaceCppArtifactsTests = LeakDetectionFixture;

    TEST_F(ReplaceCppArtifactsTests, KnownAnswers)
    {
        struct Case { const char* m_input; const char* m_expected; };
        const Case cases[] = {
            { "", "" },
            { "float", "float" },
            { "name_", "name_" },                          // unchanged names keep a trailing '_'
            { "AZStd::string", "string" },
            { "AZ::Entity", "AZ_Entity" },
            { "EntityId*", "EntityIdPtr" },
            { "const Vector3&", "constVector3Ref" },
            { "AZStd::vector<float, AZStd::allocator>", "vector_float" },
            { "my_allocator_", "my" },                      // only "allocator" is removed from an all-identifier name
            { "allocator", "" },
            { "AZStdallocator::", "AZStd" },                // the replacements apply in order: "allocator" removal forms "AZStd::" late
            { "a-b", "ab" },
            { "pair<int,int>", "pair_int_int" },
        };
        for (const Case& c : cases)
        {
            EXPECT_EQ(AZ::ReplaceCppArtifacts(c.m_input), AZStd::string(c.m_expected)) << "input: '" << c.m_input << "'";
            EXPECT_EQ(ReferenceReplaceCppArtifacts(c.m_input), AZStd::string(c.m_expected)) << "reference, input: '" << c.m_input << "'";
        }
    }

    TEST_F(ReplaceCppArtifactsTests, MatchesReference_AllShortStrings)
    {
        // Every string of up to 3 characters over an alphabet holding each class the function treats differently.
        const char alphabet[] = { 'a', 'Z', '9', '_', ':', '<', '>', '*', '&', ',', ' ', '-', '\xE9' };
        const size_t n = AZ_ARRAY_SIZE(alphabet);
        size_t compared = 0;
        AZStd::string s;
        for (size_t length = 0; length <= 3; ++length)
        {
            size_t combinations = 1;
            for (size_t i = 0; i < length; ++i)
            {
                combinations *= n;
            }
            for (size_t index = 0; index < combinations; ++index)
            {
                s.clear();
                size_t rest = index;
                for (size_t i = 0; i < length; ++i)
                {
                    s.push_back(alphabet[rest % n]);
                    rest /= n;
                }
                ASSERT_EQ(AZ::ReplaceCppArtifacts(s), ReferenceReplaceCppArtifacts(s)) << "input: '" << s.c_str() << "'";
                ++compared;
            }
        }
        EXPECT_EQ(compared, size_t(1 + 13 + 13 * 13 + 13 * 13 * 13));
    }

    TEST_F(ReplaceCppArtifactsTests, MatchesReference_TokenStrings)
    {
        // Random concatenations of the replaced patterns, their fragments and ordinary characters, so that patterns
        // overlap, are split, and are formed by earlier replacements.
        const char* tokens[] = { "AZStd::", "AZStd", "td::", "allocator", "alloc", "ator", "::", ":", "<", ">", "*", "&",
                                 ",", "_", " ", "x", "9", "Q", "\xC3\xA9", "-", "const ", "Vector3" };
        const AZ::u64 tokenCount = AZ_ARRAY_SIZE(tokens);
        SplitMix64 random(0x0D3E5EEDull);
        AZStd::string s;
        for (int sample = 0; sample < 4000; ++sample)
        {
            s.clear();
            const AZ::u64 length = random.Next() % 9;
            for (AZ::u64 i = 0; i < length; ++i)
            {
                s += tokens[random.Next() % tokenCount];
            }
            ASSERT_EQ(AZ::ReplaceCppArtifacts(s), ReferenceReplaceCppArtifacts(s)) << "input: '" << s.c_str() << "'";
        }
    }

    namespace
    {
        // The description ScriptContext built inline for a method without a debug description before
        // AZ::BuildScriptMethodDescription, kept verbatim as the reference.
        AZStd::string ReferenceScriptMethodDescription(const AZ::BehaviorMethod& method)
        {
            AZStd::string functionName;
            if (method.HasResult())
            {
                AZStd::string resultName = method.GetResult()->m_name;
                AZ::StripQualifiers(resultName);

                functionName += "[=";
                functionName += AZ::ReplaceCppArtifacts(resultName);
                functionName += "]";
                if (method.GetNumArguments() > 0)
                {
                    functionName += " ";
                }
            }

            for (size_t i = 0; i < method.GetNumArguments(); ++i)
            {
                AZStd::string paramName = method.GetArgument(i)->m_name;
                AZ::StripQualifiers(paramName);

                functionName += AZ::ReplaceCppArtifacts(paramName);
                if (i != method.GetNumArguments() - 1)
                {
                    functionName += ", ";
                }
            }

            if (AZ::StringFunc::Replace(functionName, "ScriptDataContext", "...", true))
            {
                functionName.insert(0, "[=...] ");
            }
            return functionName;
        }

        struct DescriptionTestClass
        {
            AZ_TYPE_INFO(DescriptionTestClass, "{3C0C7F1B-7B0E-4E5B-9A3D-0D9C5A6F2B11}");
            AZ_CLASS_ALLOCATOR(DescriptionTestClass, AZ::SystemAllocator);
            static void Generic(AZ::ScriptDataContext&) {}
            static const AZStd::vector<AZStd::string>* Pointers(const AZStd::string&, int*, const AZStd::vector<float>&) { return nullptr; }
            void NoArguments() {}
            float Value() const { return 0.0f; }
        };
    }

    using BuildScriptMethodDescriptionTests = LeakDetectionFixture;

    TEST_F(BuildScriptMethodDescriptionTests, AppendCppArtifactsReplaced_AppendsWhatReplaceCppArtifactsReturns)
    {
        const char* names[] = { "", "float", "Vector3", "_under_score9", "AZStd::vector<float, AZStd::allocator>", "int*", "const char&",
            "allocatorX", "a::b", "Map<int,AZStd::string>", "x y", "\xe9t\xe9" };
        for (const char* name : names)
        {
            AZStd::string out = "prefix:";
            AZ::AppendCppArtifactsReplaced(out, name);
            EXPECT_EQ(out, AZStd::string("prefix:") + AZ::ReplaceCppArtifacts(name)) << name;
        }
    }

    TEST_F(BuildScriptMethodDescriptionTests, MatchesTheReference_ForEveryMethodOfTheMathReflectionAndATestClass)
    {
        AZ::BehaviorContext behaviorContext;
        AZ::MathReflect(&behaviorContext);
        behaviorContext.Class<DescriptionTestClass>()
            ->Method("Generic", &DescriptionTestClass::Generic)
            ->Method("Pointers", &DescriptionTestClass::Pointers)
            ->Method("NoArguments", &DescriptionTestClass::NoArguments)
            ->Method("Value", &DescriptionTestClass::Value);

        // one pair of strings for every method, as ScriptContext uses them
        AZStd::string description;
        AZStd::string scratch;
        size_t compared = 0;
        bool sawGeneric = false;
        auto compare = [&](const AZ::BehaviorMethod* method, const AZStd::string& where)
        {
            if (!method)
            {
                return;
            }
            AZ::BuildScriptMethodDescription(*method, description, scratch);
            const AZStd::string reference = ReferenceScriptMethodDescription(*method);
            EXPECT_EQ(description, reference) << where.c_str();
            sawGeneric = sawGeneric || reference.starts_with("[=...] ");
            ++compared;
        };
        for (const auto& [name, method] : behaviorContext.m_methods)
        {
            compare(method, name);
        }
        for (const auto& [className, behaviorClass] : behaviorContext.m_classes)
        {
            for (const auto& [name, method] : behaviorClass->m_methods)
            {
                compare(method, className + "." + name);
            }
            for (const auto& [name, property] : behaviorClass->m_properties)
            {
                compare(property->m_getter, className + "." + name + " get");
                compare(property->m_setter, className + "." + name + " set");
            }
            for (const AZ::BehaviorMethod* constructor : behaviorClass->m_constructors)
            {
                compare(constructor, className + " constructor");
            }
        }
        EXPECT_GT(compared, 500u) << "too few methods compared to prove anything";
        EXPECT_TRUE(sawGeneric) << "the ScriptDataContext case was not reached";
        printf("BuildScriptMethodDescription: %zu methods compared\n", compared);
    }
} // namespace UnitTest
