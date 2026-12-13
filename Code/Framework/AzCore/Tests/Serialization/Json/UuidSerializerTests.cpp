/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/Math/UuidSerializer.h>
#include <AzCore/std/string/regex.h>
#include <Tests/Serialization/Json/BaseJsonSerializerFixture.h>
#include <Tests/Serialization/Json/JsonSerializerConformityTests.h>

namespace JsonSerializationTests
{
    class UuidSerializerTestDescription
        : public JsonSerializerConformityTestDescriptor<AZ::Uuid>
    {
    public:
        AZStd::shared_ptr<AZ::BaseJsonSerializer> CreateSerializer() override
        {
            return AZStd::make_shared<AZ::JsonUuidSerializer>();
        }

        AZStd::shared_ptr<AZ::Uuid> CreateDefaultInstance() override
        {
            return AZStd::make_shared<AZ::Uuid>(AZ::Uuid::CreateNull());
        }

        AZStd::shared_ptr<AZ::Uuid> CreateFullySetInstance() override
        {
            return AZStd::make_shared<AZ::Uuid>("{5E970016-0039-4454-8E0D-5EE58A390324}");
        }

        AZStd::string_view GetJsonForFullySetInstance() override
        {
            return R"("{5E970016-0039-4454-8E0D-5EE58A390324}")";
        }

        void ConfigureFeatures(JsonSerializerConformityTestDescriptorFeatures& features) override
        {
            features.EnableJsonType(rapidjson::kStringType);
            features.m_supportsPartialInitialization = false;
            features.m_supportsInjection = false;
        }

        bool AreEqual(const AZ::Uuid& lhs, const AZ::Uuid& rhs) override
        {
            return lhs == rhs;
        }
    };

    using UuidSerializerConformityTestTypes = ::testing::Types<UuidSerializerTestDescription>;
    IF_JSON_CONFORMITY_ENABLED(INSTANTIATE_TYPED_TEST_SUITE_P(JsonUuidSerializer, JsonSerializerConformityTests, UuidSerializerConformityTestTypes));
    
    class JsonUuidSerializerTests
        : public BaseJsonSerializerFixture
    {
    public:
        void SetUp() override
        {
            BaseJsonSerializerFixture::SetUp();
            m_serializer = AZStd::make_unique<AZ::JsonUuidSerializer>();
        }

        void TearDown() override
        {
            m_serializer.reset();
            BaseJsonSerializerFixture::TearDown();
        }

    protected:
        AZStd::unique_ptr<AZ::JsonUuidSerializer> m_serializer;
        AZ::Uuid m_testValue = AZ::Uuid("{8651B6DA-9792-407C-A46D-A6E2E39CA900}");
        AZ::Uuid m_testValueAlternative = AZ::Uuid("{01A6F1D2-BFCE-431A-B33A-D1C29672EDBC}");
    };

    TEST_F(JsonUuidSerializerTests, Load_ParseStringValueFormatWithDashes_ValidUuidReturned)
    {
        using namespace AZ::JsonSerializationResult;

        rapidjson::Value testValue;
        testValue.SetString(m_testValue.ToString<AZStd::string>(true, true).c_str(), m_jsonDocument->GetAllocator());
        AZ::Uuid convertedValue = AZ::Uuid::CreateNull();
        ResultCode result = m_serializer->Load(&convertedValue, azrtti_typeid<AZ::Uuid>(), testValue, *m_jsonDeserializationContext);
        EXPECT_EQ(Outcomes::Success, result.GetOutcome());
        EXPECT_EQ(m_testValue, convertedValue);
    }

    TEST_F(JsonUuidSerializerTests, Load_ParseStringValueFormatWithoutDashes_ValidUuidReturned)
    {
        using namespace AZ::JsonSerializationResult;

        rapidjson::Value testValue;
        testValue.SetString(m_testValue.ToString<AZStd::string>(true, false).c_str(), m_jsonDocument->GetAllocator());
        AZ::Uuid convertedValue = AZ::Uuid::CreateNull();
        ResultCode result = m_serializer->Load(&convertedValue, azrtti_typeid<AZ::Uuid>(), testValue, *m_jsonDeserializationContext);
        EXPECT_EQ(Outcomes::Success, result.GetOutcome());
        EXPECT_EQ(m_testValue, convertedValue);
    }

    TEST_F(JsonUuidSerializerTests, Load_ParseStringValueWithExtraCharacters_ValidUuidReturned)
    {
        using namespace AZ::JsonSerializationResult;

        rapidjson::Value testValue;
        AZStd::string uuidString = m_testValue.ToString<AZStd::string>();
        uuidString += " hello world";
        testValue.SetString(uuidString.c_str(), m_jsonDocument->GetAllocator());
        AZ::Uuid convertedValue = AZ::Uuid::CreateNull();
        ResultCode result = m_serializer->Load(&convertedValue, azrtti_typeid<AZ::Uuid>(), testValue, *m_jsonDeserializationContext);
        EXPECT_EQ(Outcomes::Success, result.GetOutcome());
        EXPECT_EQ(m_testValue, convertedValue);
    }

    TEST_F(JsonUuidSerializerTests, Load_ParseStringValueWithEmbeddedUuid_ValidUuidReturned)
    {
        using namespace AZ::JsonSerializationResult;

        rapidjson::Value testValue;
        AZStd::string uuidString = "Hello";
        uuidString += m_testValue.ToString<AZStd::string>();
        uuidString += "world";
        testValue.SetString(uuidString.c_str(), m_jsonDocument->GetAllocator());
        AZ::Uuid convertedValue = AZ::Uuid::CreateNull();
        ResultCode result = m_serializer->Load(&convertedValue, azrtti_typeid<AZ::Uuid>(), testValue, *m_jsonDeserializationContext);
        EXPECT_EQ(Outcomes::Success, result.GetOutcome());
        EXPECT_EQ(m_testValue, convertedValue);
    }

    TEST_F(JsonUuidSerializerTests, Load_ParseInvalidStringValue_ErrorReturnedAndUuidNotChanged)
    {
        using namespace AZ::JsonSerializationResult;

        rapidjson::Value testValue;
        testValue.SetString(rapidjson::StringRef("Hello world"));
        AZ::Uuid convertedValue = m_testValue;
        ResultCode result = m_serializer->Load(&convertedValue, azrtti_typeid<AZ::Uuid>(), testValue, *m_jsonDeserializationContext);
        EXPECT_EQ(Outcomes::Unsupported, result.GetOutcome());
        EXPECT_EQ(m_testValue, convertedValue);
    }

    TEST_F(JsonUuidSerializerTests, Load_ParseInvalidUuid_ErrorReturnedAndUuidNotChanged)
    {
        using namespace AZ::JsonSerializationResult;

        rapidjson::Value testValue;
        testValue.SetString(rapidjson::StringRef("{8651B6DA-9792-407C-A46D-AXXX39CA900}"));
        AZ::Uuid convertedValue = m_testValue;
        ResultCode result = m_serializer->Load(&convertedValue, azrtti_typeid<AZ::Uuid>(), testValue, *m_jsonDeserializationContext);
        EXPECT_EQ(Outcomes::Unsupported, result.GetOutcome());
        EXPECT_EQ(m_testValue, convertedValue);
    }

    TEST_F(JsonUuidSerializerTests, Load_ParseWithMissingPart_ErrorReturnedAndUuidNotChanged)
    {
        using namespace AZ::JsonSerializationResult;

        rapidjson::Value testValue;
        testValue.SetString(rapidjson::StringRef("{51CD2896-A963-4CA1-AE9039AEBDA72364}"));
        AZ::Uuid convertedValue = m_testValue;
        ResultCode result = m_serializer->Load(&convertedValue, azrtti_typeid<AZ::Uuid>(), testValue, *m_jsonDeserializationContext);
        EXPECT_EQ(Outcomes::Unsupported, result.GetOutcome());
        EXPECT_EQ(m_testValue, convertedValue);
    }

    TEST_F(JsonUuidSerializerTests, Load_ParseStringWithMultipleUuids_FirstValidUuidReturned)
    {
        using namespace AZ::JsonSerializationResult;

        rapidjson::Value testValue;
        AZStd::string uuidString = m_testValue.ToString<AZStd::string>();
        uuidString += m_testValueAlternative.ToString<AZStd::string>();
        testValue.SetString(uuidString.c_str(), m_jsonDocument->GetAllocator());
        AZ::Uuid convertedValue = AZ::Uuid::CreateNull();
        ResultCode result = m_serializer->Load(&convertedValue, azrtti_typeid<AZ::Uuid>(), testValue, *m_jsonDeserializationContext);
        EXPECT_EQ(Outcomes::Success, result.GetOutcome());
        EXPECT_EQ(m_testValue, convertedValue);
    }
    // Generated strings around and inside uuid patterns (dashes in some groups only, either case, groups one digit short or
    // long, missing braces, several candidates, other characters): Load must find the same uuid as the regular expression
    // search for the pattern it uses, and fail where that search finds nothing (or where the found text is not a uuid).
    TEST_F(JsonUuidSerializerTests, Load_GeneratedStrings_SameResultAsTheRegexSearch)
    {
        using namespace AZ::JsonSerializationResult;
        const AZStd::regex uuidFormat(R"(\{[a-f0-9]{8}-?[a-f0-9]{4}-?[a-f0-9]{4}-?[a-f0-9]{4}-?[a-f0-9]{12}\})",
            AZStd::regex_constants::icase | AZStd::regex_constants::optimize);

        AZ::u64 state = 0xC2B2AE3D27D4EB4Full;
        auto next = [&state](AZ::u32 bound)
        {
            state = state * 6364136223846793005ull + 1442695040888963407ull;
            return static_cast<AZ::u32>((state >> 33) % bound);
        };
        const char hexDigits[] = "0123456789abcdefABCDEF";
        const char others[] = "{}-gGzZ x:,\"";
        auto appendCandidate = [&](AZStd::string& text)
        {
            text += next(8) == 0 ? '[' : '{';
            const int groups[] = { 8, 4, 4, 4, 12 };
            for (int group = 0; group < 5; ++group)
            {
                if (group > 0 && next(2) == 0)
                {
                    text += '-';
                }
                int length = groups[group];
                const AZ::u32 change = next(12);
                length += change == 0 ? -1 : (change == 1 ? 1 : 0); // sometimes a digit short or long
                for (int digit = 0; digit < length; ++digit)
                {
                    text += next(40) == 0 ? others[next(sizeof(others) - 1)] : hexDigits[next(sizeof(hexDigits) - 1)];
                }
            }
            if (next(8) != 0)
            {
                text += '}';
            }
        };

        int matchedCount = 0;
        int unmatchedCount = 0;
        for (int i = 0; i < 3000; ++i)
        {
            AZStd::string text;
            const AZ::u32 pieces = 1 + next(4);
            for (AZ::u32 piece = 0; piece < pieces; ++piece)
            {
                if (next(3) == 0)
                {
                    for (AZ::u32 c = next(6); c > 0; --c)
                    {
                        text += others[next(sizeof(others) - 1)];
                    }
                }
                else
                {
                    appendCandidate(text);
                }
            }

            AZ::Uuid expected = AZ::Uuid::CreateRandom();
            bool expectSuccess = false;
            AZStd::smatch match;
            if (AZStd::regex_search(text.c_str(), text.c_str() + text.size(), match, uuidFormat))
            {
                const AZ::Uuid found = AZ::Uuid::CreateString(match[0].first, match.suffix().first - match[0].first);
                if (!found.IsNull())
                {
                    expected = found;
                    expectSuccess = true;
                }
            }

            rapidjson::Value testValue;
            testValue.SetString(text.c_str(), static_cast<rapidjson::SizeType>(text.size()), m_jsonDocument->GetAllocator());
            const AZ::Uuid before = AZ::Uuid::CreateRandom();
            AZ::Uuid convertedValue = before;
            ResultCode result = m_serializer->Load(&convertedValue, azrtti_typeid<AZ::Uuid>(), testValue, *m_jsonDeserializationContext);
            if (expectSuccess)
            {
                ASSERT_EQ(Outcomes::Success, result.GetOutcome()) << text.c_str();
                ASSERT_EQ(expected, convertedValue) << text.c_str();
                ++matchedCount;
            }
            else
            {
                ASSERT_NE(Outcomes::Success, result.GetOutcome()) << text.c_str();
                ASSERT_EQ(before, convertedValue) << text.c_str();
                ++unmatchedCount;
            }
        }
        EXPECT_GT(matchedCount, 300);
        EXPECT_GT(unmatchedCount, 300);
    }
} // namespace JsonSerializationTests
