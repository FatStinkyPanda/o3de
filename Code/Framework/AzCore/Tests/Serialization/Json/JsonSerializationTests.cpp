/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/PlatformDef.h>

#include <AzCore/JSON/pointer.h>
#include <AzCore/Serialization/Json/StackedString.h>
#include <AzCore/std/smart_ptr/make_shared.h>
#include <AzCore/std/smart_ptr/shared_ptr.h>

#include <Tests/SerializeContextFixture.h>
#include <Tests/Serialization/Json/JsonSerializationTests.h>
#include <Tests/Serialization/Json/JsonSerializerMock.h>
#include <Tests/Serialization/Json/TestCases.h>
    
namespace JsonSerializationTests
{
    template<typename T>
    class TypedJsonSerializationTests 
        : public JsonSerializationTests
    {
    public:
        using SerializableStruct = T;

        ~TypedJsonSerializationTests() override = default;

        void Reflect(bool fullReflection)
        {
            SerializableStruct::Reflect(m_serializeContext, fullReflection);
            m_fullyReflected = fullReflection;
        }

        bool m_fullyReflected = true;
    };

    TYPED_TEST_SUITE(TypedJsonSerializationTests, JsonSerializationTestCases);

    TYPED_TEST(TypedJsonSerializationTests, Store_SerializedDefaultInstance_EmptyJsonReturned)
    {
        using namespace AZ::JsonSerializationResult;

        this->Reflect(true);
        this->m_serializationSettings->m_keepDefaults = false;

        TypeParam instance;
        ResultCode result = AZ::JsonSerialization::Store(*this->m_jsonDocument, this->m_jsonDocument->GetAllocator(), instance, *this->m_serializationSettings);
        EXPECT_EQ(Outcomes::DefaultsUsed, result.GetOutcome());
        this->Expect_DocStrEq("{}");
    }

    TYPED_TEST(TypedJsonSerializationTests, Load_EmptyJson_SucceedsAndObjectMatchesDefaults)
    {
        using namespace AZ::JsonSerializationResult;

        this->Reflect(true);
        this->m_jsonDocument->Parse("{}");

        TypeParam loadInstance;
        ResultCode loadResult = AZ::JsonSerialization::Load(loadInstance, *this->m_jsonDocument, *this->m_deserializationSettings);
        ASSERT_EQ(Outcomes::DefaultsUsed, loadResult.GetOutcome());
        
        TypeParam expectedInstance;
        EXPECT_TRUE(loadInstance.Equals(expectedInstance, this->m_fullyReflected));
    }

    TYPED_TEST(TypedJsonSerializationTests, Store_SerializeWithoutDefaults_StoredSuccessfullyAndJsonMatches)
    {
        using namespace AZ::JsonSerializationResult;

        this->Reflect(true);
        this->m_serializationSettings->m_keepDefaults = false;

        auto description = TypeParam::GetInstanceWithoutDefaults();
        ResultCode result = AZ::JsonSerialization::Store(*this->m_jsonDocument, this->m_jsonDocument->GetAllocator(),
            *description.m_instance, *this->m_serializationSettings);
        EXPECT_EQ(Processing::Completed, result.GetProcessing());
        EXPECT_EQ(Outcomes::Success, result.GetOutcome());
        this->Expect_DocStrEq(description.m_jsonWithStrippedDefaults);
    }

    TYPED_TEST(TypedJsonSerializationTests, Load_JsonWithoutDefaults_SucceedsAndObjectMatches)
    {
        using namespace AZ::JsonSerializationResult;

        this->Reflect(true);
        auto description = TypeParam::GetInstanceWithoutDefaults();
        this->m_jsonDocument->Parse(description.m_jsonWithStrippedDefaults);

        TypeParam loadInstance;
        ResultCode loadResult = AZ::JsonSerialization::Load(loadInstance, *this->m_jsonDocument, *this->m_deserializationSettings);
        ASSERT_EQ(Outcomes::Success, loadResult.GetOutcome());
        EXPECT_TRUE(loadInstance.Equals(*description.m_instance, this->m_fullyReflected));
    }

    TYPED_TEST(TypedJsonSerializationTests, Store_SerializeWithSomeDefaults_StoredSuccessfullyAndJsonMatches)
    {
        using namespace AZ::JsonSerializationResult;

        this->Reflect(true);
        this->m_serializationSettings->m_keepDefaults = false;

        auto description = TypeParam::GetInstanceWithSomeDefaults();
        ResultCode result = AZ::JsonSerialization::Store(*this->m_jsonDocument, this->m_jsonDocument->GetAllocator(),
            *description.m_instance, *this->m_serializationSettings);
        
        bool partialDefaultsSupported = TypeParam::SupportsPartialDefaults;
        EXPECT_EQ(partialDefaultsSupported ? Outcomes::PartialDefaults : Outcomes::DefaultsUsed, result.GetOutcome());
        this->Expect_DocStrEq(description.m_jsonWithStrippedDefaults);
    }

    TYPED_TEST(TypedJsonSerializationTests, Load_JsonWithSomeDefaults_SucceedsAndObjectMatches)
    {
        using namespace AZ::JsonSerializationResult;

        this->Reflect(true);
        auto description = TypeParam::GetInstanceWithSomeDefaults();
        this->m_jsonDocument->Parse(description.m_jsonWithStrippedDefaults);

        TypeParam loadInstance;
        ResultCode loadResult = AZ::JsonSerialization::Load(loadInstance, *this->m_jsonDocument, *this->m_deserializationSettings);
        bool validResult =
            loadResult.GetOutcome() == Outcomes::Success ||
            loadResult.GetOutcome() == Outcomes::DefaultsUsed ||
            loadResult.GetOutcome() == Outcomes::PartialDefaults;
        EXPECT_TRUE(validResult);
        EXPECT_TRUE(loadInstance.Equals(*description.m_instance, this->m_fullyReflected));
    }

    TYPED_TEST(TypedJsonSerializationTests, Store_SerializeWithSomeDefaultsKept_StoredSuccessfullyAndJsonMatches)
    {
        using namespace AZ::JsonSerializationResult;

        this->Reflect(true);
        this->m_serializationSettings->m_keepDefaults = true;

        auto description = TypeParam::GetInstanceWithSomeDefaults();
        ResultCode result = AZ::JsonSerialization::Store(*this->m_jsonDocument, this->m_jsonDocument->GetAllocator(),
            *description.m_instance, *this->m_serializationSettings);
        
        EXPECT_EQ(Outcomes::Success, result.GetOutcome());
        this->Expect_DocStrEq(description.m_jsonWithKeptDefaults);
    }

    TYPED_TEST(TypedJsonSerializationTests, Load_JsonWithSomeDefaultsKept_SucceedsAndObjectMatches)
    {
        using namespace AZ::JsonSerializationResult;

        this->Reflect(true);
        auto description = TypeParam::GetInstanceWithSomeDefaults();
        this->m_jsonDocument->Parse(description.m_jsonWithKeptDefaults);

        TypeParam loadInstance;
        ResultCode loadResult = AZ::JsonSerialization::Load(loadInstance, *this->m_jsonDocument, *this->m_deserializationSettings);
        ASSERT_EQ(Outcomes::Success, loadResult.GetOutcome());
        EXPECT_TRUE(loadInstance.Equals(*description.m_instance, this->m_fullyReflected));
    }

    TYPED_TEST(TypedJsonSerializationTests, Store_SerializeWithUnknownType_UnknownTypeReturned)
    {
        using namespace AZ::JsonSerializationResult;

        this->Reflect(false);
        this->m_serializationSettings->m_keepDefaults = true;

        auto description = TypeParam::GetInstanceWithoutDefaults();
        ResultCode result = AZ::JsonSerialization::Store(*this->m_jsonDocument, this->m_jsonDocument->GetAllocator(),
            *description.m_instance, *this->m_serializationSettings);
        EXPECT_EQ(Outcomes::Unknown, result.GetOutcome());
    }

    TYPED_TEST(TypedJsonSerializationTests, LoadAndStore_RoundTrip_StoredObjectCanBeLoadedAgain)
    {
        using namespace AZ::JsonSerializationResult;

        this->Reflect(true);
        this->m_serializationSettings->m_keepDefaults = true;
        auto description = TypeParam::GetInstanceWithoutDefaults();

        ResultCode storeResult = AZ::JsonSerialization::Store(*this->m_jsonDocument, this->m_jsonDocument->GetAllocator(),
            *description.m_instance, *this->m_serializationSettings);
        ASSERT_NE(Processing::Halted, storeResult.GetProcessing());

        TypeParam loadInstance;
        ResultCode loadResult = AZ::JsonSerialization::Load(loadInstance, *this->m_jsonDocument, *this->m_deserializationSettings);
        ASSERT_NE(Processing::Halted, loadResult.GetProcessing());
        EXPECT_TRUE(loadInstance.Equals(*description.m_instance, this->m_fullyReflected));
    }

    TYPED_TEST(TypedJsonSerializationTests, Load_JsonAdditionalFields_SucceedsAndObjectMatches)
    {
        using namespace AZ::JsonSerializationResult;

        this->Reflect(true);
        auto description = TypeParam::GetInstanceWithoutDefaults();
        this->m_jsonDocument->Parse(description.m_jsonWithStrippedDefaults);
        this->InjectAdditionalFields(*this->m_jsonDocument, rapidjson::kStringType, this->m_jsonDocument->GetAllocator());

        TypeParam loadInstance;
        ResultCode loadResult = AZ::JsonSerialization::Load(loadInstance, *this->m_jsonDocument, *this->m_deserializationSettings);
        ASSERT_NE(Processing::Halted, loadResult.GetProcessing());
        EXPECT_TRUE(loadInstance.Equals(*description.m_instance, this->m_fullyReflected));
    }

    // Load

    TEST_F(JsonSerializationTests, Load_PrimitiveAtTheRoot_SucceedsAndObjectMatches)
    {
        using namespace AZ::JsonSerializationResult;

        m_jsonDocument->Parse("true");

        bool loadValue = false;
        ResultCode loadResult = AZ::JsonSerialization::Load(loadValue, *m_jsonDocument, *m_deserializationSettings);
        ASSERT_EQ(Outcomes::Success, loadResult.GetOutcome());
        EXPECT_TRUE(loadValue);
    }

    TEST_F(JsonSerializationTests, Load_ArrayAtTheRoot_SucceedsAndObjectMatches)
    {
        using namespace AZ::JsonSerializationResult;

        // Since there's no class that will register the container as part of the reflection process
        // explicitly register the container by forcing the creation of generic info specifically
        // for the containers type and template argument.
        auto genericInfo = AZ::SerializeGenericTypeInfo<AZStd::vector<int>>::GetGenericInfo();
        ASSERT_NE(nullptr, genericInfo);
        genericInfo->Reflect(m_serializeContext.get());

        m_jsonDocument->Parse("[13,42,88]");

        AZStd::vector<int> loadValues;
        ResultCode loadResult = AZ::JsonSerialization::Load(loadValues, *m_jsonDocument, *m_deserializationSettings);
        ASSERT_EQ(Outcomes::Success, loadResult.GetOutcome());
        EXPECT_EQ(loadValues, AZStd::vector<int>({ 13, 42, 88 }));
    }

    TEST_F(JsonSerializationTests, Load_PointerToUnregisteredClass_ReturnsUnknown)
    {
        using namespace AZ::JsonSerializationResult;

        auto scopedReflector = [](AZ::SerializeContext* serializeContext)
        {
            serializeContext->Class<ClassWithPointerToUnregisteredClass>()
                ->Field("ptr", &ClassWithPointerToUnregisteredClass::m_ptr);
        };
        UnitTest::ScopedSerializeContextReflector scopedJsonReflector(*m_serializeContext, { AZStd::move(scopedReflector) });
        m_jsonDocument->Parse(R"(
            {
                "ptr":
                {
                    "$type": "{9E69A37B-22BD-4E3F-9A80-63D902966591}"
                }
            })");
        ASSERT_FALSE(m_jsonDocument->HasParseError());

        ClassWithPointerToUnregisteredClass value;
        ResultCode loadResult = AZ::JsonSerialization::Load(value, *m_jsonDocument, *m_deserializationSettings);
        EXPECT_EQ(Outcomes::Unknown, loadResult.GetOutcome());
    }

    // Tests if a "$type" that's not needed doesn't have side effects because it doesn't give a polymorphic instance.
    TEST_F(JsonSerializationTests, Load_PointerToSameClass_SucceedsAndObjectMatches)
    {
        using namespace AZ::JsonSerializationResult;

        ComplexNullInheritedPointer::Reflect(m_serializeContext, true);

        m_jsonDocument->Parse(
            R"({
                    "pointer": 
                    {
                        "$type": "BaseClass"
                    }
                })");

        ComplexNullInheritedPointer instance;
        ResultCode loadResult = AZ::JsonSerialization::Load(instance, *m_jsonDocument, *m_deserializationSettings);
        ASSERT_EQ(Outcomes::DefaultsUsed, loadResult.GetOutcome());

        ASSERT_NE(nullptr, instance.m_pointer);
        EXPECT_EQ(azrtti_typeid(instance.m_pointer), azrtti_typeid<BaseClass>());
    }

    TEST_F(JsonSerializationTests, Load_InvalidPointerName_FailsToConvert)
    {
        using namespace AZ::JsonSerializationResult;

        ComplexNullInheritedPointer::Reflect(m_serializeContext, true);

        m_jsonDocument->Parse(
            R"({
                    "pointer": 
                    {
                        "$type": "Invalid"
                    }
                })");

        ComplexNullInheritedPointer instance;
        ResultCode loadResult = AZ::JsonSerialization::Load(instance, *m_jsonDocument, *m_deserializationSettings);
        EXPECT_EQ(Outcomes::Unknown, loadResult.GetOutcome());
        EXPECT_EQ(Processing::Halted, loadResult.GetProcessing());
    }

    TEST_F(JsonSerializationTests, Load_LoadToNullPtr_ReturnsCatastrophic)
    {
        using namespace AZ::JsonSerializationResult;

        ResultCode loadResult = AZ::JsonSerialization::Load(nullptr, azrtti_typeid<int>(), *m_jsonDocument, *m_deserializationSettings);
        EXPECT_EQ(Outcomes::Catastrophic, loadResult.GetOutcome());
    }

    TEST_F(JsonSerializationTests, Load_UnrelatedPointerType_FailsToCast)
    {
        using namespace AZ::JsonSerializationResult;

        ComplexNullInheritedPointer::Reflect(m_serializeContext, true);
        SimpleClass::Reflect(m_serializeContext, true);

        m_jsonDocument->Parse(
            R"({
                    "pointer": 
                    {
                        "$type": "SimpleClass"
                    }
                })");

        ComplexNullInheritedPointer instance;
        ResultCode loadResult = AZ::JsonSerialization::Load(instance, *m_jsonDocument, *m_deserializationSettings);
        EXPECT_EQ(Outcomes::TypeMismatch, loadResult.GetOutcome());
        EXPECT_EQ(Processing::Halted, loadResult.GetProcessing());
    }

    // Store

    TEST_F(JsonSerializationTests, Store_PrimitiveAtTheRoot_ReturnsSuccessAndTheValueAtTheRoot)
    {
        using namespace AZ::JsonSerializationResult;

        m_serializationSettings->m_keepDefaults = true;

        bool value = true;
        ResultCode result = AZ::JsonSerialization::Store(*m_jsonDocument, m_jsonDocument->GetAllocator(), value, *m_serializationSettings);
        ASSERT_EQ(Outcomes::Success, result.GetOutcome());
        Expect_DocStrEq("true");
    }

    TEST_F(JsonSerializationTests, Store_ArrayAtTheRoot_ReturnsSuccessAndTheArrayAtTheRoot)
    {
        using namespace AZ::JsonSerializationResult;

        // Since there's no class that will register the container as part of the reflection process
        // explicitly register the container by forcing the creation of generic info specifically
        // for the containers type and template argument.
        auto genericInfo = AZ::SerializeGenericTypeInfo<AZStd::vector<int>>::GetGenericInfo();
        ASSERT_NE(nullptr, genericInfo);
        genericInfo->Reflect(m_serializeContext.get());

        m_serializationSettings->m_keepDefaults = true;

        AZStd::vector<int> values = { 13, 42, 88 };
        ResultCode result = AZ::JsonSerialization::Store(*m_jsonDocument, m_jsonDocument->GetAllocator(), values, *m_serializationSettings);
        ASSERT_EQ(Outcomes::Success, result.GetOutcome());
        Expect_DocStrEq("[13,42,88]");
    }

    TEST_F(JsonSerializationTests, Store_ClassWithoutMembers_ReturnsDefaultsUsed)
    {
        using namespace AZ::JsonSerializationResult;

        m_serializeContext->Class<EmptyClass>()->SerializeWithNoData();

        EmptyClass instance;
        ResultCode result = AZ::JsonSerialization::Store(*m_jsonDocument, m_jsonDocument->GetAllocator(), instance, *m_serializationSettings);
        ASSERT_EQ(Outcomes::DefaultsUsed, result.GetOutcome());
    }

    TEST_F(JsonSerializationTests, Store_ClassWithoutMembersAndDefaultsKept_ReturnsSuccess)
    {
        using namespace AZ::JsonSerializationResult;

        m_serializeContext->Class<EmptyClass>()->SerializeWithNoData();

        m_serializationSettings->m_keepDefaults = true;

        EmptyClass instance;
        ResultCode result = AZ::JsonSerialization::Store(*m_jsonDocument, m_jsonDocument->GetAllocator(), instance, *m_serializationSettings);
        ASSERT_EQ(Outcomes::Success, result.GetOutcome());
    }

    TEST_F(JsonSerializationTests, Store_PointerToClassWithSameNames_SuccessWithFullyQualifiedName)
    {
        using namespace AZ::JsonSerializationResult;

        BaseClass::Reflect(m_serializeContext);
        m_serializeContext->Class<A::Inherited, BaseClass>();
        m_serializeContext->Class<B::Inherited, BaseClass>();
        m_serializeContext->Class<ConflictingNameTestClass>()
            ->Field("pointer", &ConflictingNameTestClass::m_pointer);

        m_serializationSettings->m_keepDefaults = true;

        ConflictingNameTestClass instance;
        ResultCode result = AZ::JsonSerialization::Store(*m_jsonDocument, m_jsonDocument->GetAllocator(), instance, *m_serializationSettings);
        ASSERT_EQ(Outcomes::Success, result.GetOutcome());

        rapidjson::Value* pointerType = rapidjson::Pointer("/pointer/$type").Get(*m_jsonDocument);
        ASSERT_NE(nullptr, pointerType);
        const char* type = pointerType->GetString();
        EXPECT_STRCASEEQ("{E7829F37-C577-4F2B-A85B-6F331548354C} Inherited", type);
    }

    TEST_F(JsonSerializationTests, Load_TemplatedClassWithRegisteredHandler_LoadOnHandlerCalled)
    {
        using namespace AZ::JsonSerializationResult;
        using namespace ::testing;

        m_jsonDocument->Parse(
            R"({
                    "var1": 188, 
                    "var2": 288
                })");

        TemplatedClass<int>::Reflect(m_serializeContext, true);
        m_jsonRegistrationContext->Serializer<JsonSerializerMock>()->HandlesType<TemplatedClass>();
        JsonSerializerMock* mock = reinterpret_cast<JsonSerializerMock*>(
            m_jsonRegistrationContext->GetSerializerForType(azrtti_typeid<TemplatedClass>()));
        EXPECT_CALL(*mock, Load(_, _, _, _))
            .Times(Exactly(1))
            .WillRepeatedly(Return(Result(m_deserializationSettings->m_reporting, "Test", Tasks::ReadField, Outcomes::Success, "")));

        TemplatedClass<int> instance;
        AZ::JsonSerialization::Load(instance, *m_jsonDocument, *m_deserializationSettings);

        m_serializeContext->EnableRemoveReflection();
        TemplatedClass<int>::Reflect(m_serializeContext, true);
        m_serializeContext->DisableRemoveReflection();

        m_jsonRegistrationContext->EnableRemoveReflection();
        m_jsonRegistrationContext->Serializer<JsonSerializerMock>()->HandlesType<TemplatedClass>();
        m_jsonRegistrationContext->DisableRemoveReflection();

    }

    TEST_F(JsonSerializationTests, Load_PrimitiveForInheritedClass_LoadsCorrectClass)
    {
        using namespace AZ::JsonSerializationResult;
        using namespace ::testing;

        AZStd::string json = AZStd::string::format(R"(
            {
                "%s": "SimpleInheritence",
                "base_var": -88.0,
                "var1": 88,
                "var2": 42
            })",
            AZ::JsonSerialization::TypeIdFieldIdentifier);
        m_jsonDocument->Parse(json.c_str());

        SimpleInheritence::Reflect(m_serializeContext, true);
        m_serializeContext->RegisterGenericType<AZStd::unique_ptr<BaseClass>>();
        m_jsonRegistrationContext->Serializer<JsonSerializerMock>()->HandlesType<SimpleInheritence>();
        JsonSerializerMock* mock =
            reinterpret_cast<JsonSerializerMock*>(m_jsonRegistrationContext->GetSerializerForType(azrtti_typeid<SimpleInheritence>()));
        EXPECT_CALL(*mock, Load(_, _, _, _))
            .Times(Exactly(1))
            .WillRepeatedly(Return(Result(m_deserializationSettings->m_reporting, "Test", Tasks::ReadField, Outcomes::Success, "")));

        AZStd::unique_ptr<BaseClass> instance;
        ResultCode result = AZ::JsonSerialization::Load(instance, *m_jsonDocument, *m_deserializationSettings);
        EXPECT_NE(Processing::Halted, result.GetProcessing());

        EXPECT_EQ(azrtti_typeid<SimpleInheritence>(), azrtti_typeid(*instance));

        m_serializeContext->EnableRemoveReflection();
        SimpleInheritence::Reflect(m_serializeContext, true);
        m_serializeContext->DisableRemoveReflection();

        m_jsonRegistrationContext->EnableRemoveReflection();
        m_serializeContext->RegisterGenericType<AZStd::unique_ptr<BaseClass>>();
        m_jsonRegistrationContext->Serializer<JsonSerializerMock>()->HandlesType<SimpleInheritence>();
        m_jsonRegistrationContext->DisableRemoveReflection();
    }

    TEST_F(JsonSerializationTests, Store_TemplatedClassWithRegisteredHandler_StoreOnHandlerCalled)
    {
        using namespace AZ::JsonSerializationResult;
        using namespace ::testing;

        TemplatedClass<int>::Reflect(m_serializeContext, true);
        m_jsonRegistrationContext->Serializer<JsonSerializerMock>()->HandlesType<TemplatedClass>();
        JsonSerializerMock* mock = reinterpret_cast<JsonSerializerMock*>(
            m_jsonRegistrationContext->GetSerializerForType(azrtti_typeid<TemplatedClass>()));
        EXPECT_CALL(*mock, Store(_, _, _, _, _))
            .Times(Exactly(1))
            .WillRepeatedly(Return(Result(m_serializationSettings->m_reporting, "Test", Tasks::WriteValue, Outcomes::Success, "")));

        TemplatedClass<int> instance;
        AZ::JsonSerialization::Store(*m_jsonDocument, m_jsonDocument->GetAllocator(), instance, *m_serializationSettings);

        m_serializeContext->EnableRemoveReflection();
        TemplatedClass<int>::Reflect(m_serializeContext, true);
        m_serializeContext->DisableRemoveReflection();

        m_jsonRegistrationContext->EnableRemoveReflection();
        m_jsonRegistrationContext->Serializer<JsonSerializerMock>()->HandlesType<TemplatedClass>();
        m_jsonRegistrationContext->DisableRemoveReflection();
    }

    TEST_F(JsonSerializationTests, Store_PrimitiveForInheritedClass_StoreSucceedsAndTypeIdIsAdded)
    {
        using namespace AZ::JsonSerializationResult;
        using namespace ::testing;

        SimpleInheritence::Reflect(m_serializeContext, true);
        m_serializeContext->RegisterGenericType<AZStd::unique_ptr<BaseClass>>();
        m_jsonRegistrationContext->Serializer<JsonSerializerMock>()->HandlesType<SimpleInheritence>();
        JsonSerializerMock* mock =
            reinterpret_cast<JsonSerializerMock*>(m_jsonRegistrationContext->GetSerializerForType(azrtti_typeid<SimpleInheritence>()));
        EXPECT_CALL(*mock, Store(_, _, _, _, _))
            .Times(Exactly(1))
            .WillRepeatedly([](rapidjson::Value& output, const void*, const void*, const AZ::Uuid&, AZ::JsonSerializerContext& context)
                {
                    // Insert some values to allow verification later on.
                    output.SetObject();
                    output.AddMember("base_var", -88.0, context.GetJsonAllocator());
                    output.AddMember("var1", 88, context.GetJsonAllocator());
                    output.AddMember("var2", 42, context.GetJsonAllocator());
                    return context.Report(Tasks::WriteValue, Outcomes::Success, "");
                });

        AZStd::unique_ptr<BaseClass> instance{ aznew SimpleInheritence() };
        ResultCode result = AZ::JsonSerialization::Store(*m_jsonDocument, m_jsonDocument->GetAllocator(), instance, *m_serializationSettings);
        EXPECT_NE(Processing::Halted, result.GetProcessing());

        AZStd::string compare = AZStd::string::format(R"(
            {
                "%s": "SimpleInheritence",
                "base_var": -88.0,
                "var1": 88,
                "var2": 42
            })",
            AZ::JsonSerialization::TypeIdFieldIdentifier);
        Expect_DocStrEq(compare.c_str());

        m_serializeContext->EnableRemoveReflection();
        m_serializeContext->RegisterGenericType<AZStd::unique_ptr<BaseClass>>();
        SimpleInheritence::Reflect(m_serializeContext, true);
        m_serializeContext->DisableRemoveReflection();

        m_jsonRegistrationContext->EnableRemoveReflection();
        m_jsonRegistrationContext->Serializer<JsonSerializerMock>()->HandlesType<SimpleInheritence>();
        m_jsonRegistrationContext->DisableRemoveReflection();
    }

    TEST_F(JsonSerializationTests, Store_StoreWithNullPtr_ReturnsCatastrophic)
    {
        using namespace AZ::JsonSerializationResult;

        ResultCode result = AZ::JsonSerialization::Store(*m_jsonDocument, m_jsonDocument->GetAllocator(),
            nullptr, nullptr, azrtti_typeid<int>(), *m_serializationSettings);

        EXPECT_EQ(Outcomes::Catastrophic, result.GetOutcome());
    }

    // StackedString: the path text the JSON serializers report and use for JSON pointers.
    class StackedStringTests : public UnitTest::LeakDetectionFixture
    {
    protected:
        // The JSON pointer text of one reference token, written independently of StackedString (RFC 6901, section 3).
        static AZStd::string EncodeReferenceToken(AZStd::string_view token)
        {
            AZStd::string encoded;
            for (char c : token)
            {
                if (c == '~')
                {
                    encoded += "~0";
                }
                else if (c == '/')
                {
                    encoded += "~1";
                }
                else
                {
                    encoded += c;
                }
            }
            return encoded;
        }
    };

    TEST_F(StackedStringTests, JsonPointer_TokensWithEscapeCharacters_KnownAnswers)
    {
        AZ::StackedString path(AZ::StackedString::Format::JsonPointer);
        EXPECT_EQ(AZStd::string_view(""), path.Get());
        path.Push("O3DE");
        EXPECT_EQ(AZStd::string_view("/O3DE"), path.Get());
        path.Push("TokenWith/ForwardSlash");
        EXPECT_EQ(AZStd::string_view("/O3DE/TokenWith~1ForwardSlash"), path.Get());
        path.Push("~a/b~");
        EXPECT_EQ(AZStd::string_view("/O3DE/TokenWith~1ForwardSlash/~0a~1b~0"), path.Get());
        path.Pop();
        path.Push("//~~");
        EXPECT_EQ(AZStd::string_view("/O3DE/TokenWith~1ForwardSlash/~1~1~0~0"), path.Get());
        path.Pop();
        path.Push(size_t{ 42 });
        EXPECT_EQ(AZStd::string_view("/O3DE/TokenWith~1ForwardSlash/42"), path.Get());
        path.Pop();
        path.Push("");
        EXPECT_EQ(AZStd::string_view("/O3DE/TokenWith~1ForwardSlash"), path.Get());
        path.Pop();
        path.Pop();
        path.Pop();
        EXPECT_EQ(AZStd::string_view(""), path.Get());
    }

    TEST_F(StackedStringTests, ContextPath_Tokens_KnownAnswers)
    {
        AZ::StackedString path(AZ::StackedString::Format::ContextPath);
        EXPECT_EQ(AZStd::string_view("<root>"), path.Get());
        path.Push("class");
        path.Push("a/b~c");
        path.Push(size_t{ 0 });
        EXPECT_EQ(AZStd::string_view("class.a/b~c.0"), path.Get());
        path.Pop();
        path.Pop();
        EXPECT_EQ(AZStd::string_view("class"), path.Get());
    }

    // Random push and pop sequences over tokens made of escape characters, separators and ordinary characters: the
    // JSON pointer text must equal the independently encoded tokens, and rapidjson's own JSON pointer parser must read
    // the original tokens back from it.
    TEST_F(StackedStringTests, JsonPointer_GeneratedPushPopSequences_MatchIndependentEncodingAndParseBack)
    {
        constexpr char alphabet[] = { 'a', 'Z', '0', '1', '~', '/', '.', ' ' };
        AZ::u64 state = 0x9E3779B97F4A7C15ull;
        auto next = [&state](AZ::u64 bound)
        {
            state = state * 6364136223846793005ull + 1442695040888963407ull;
            return static_cast<size_t>((state >> 33) % bound);
        };

        for (int sequence = 0; sequence < 200; ++sequence)
        {
            AZ::StackedString path(AZ::StackedString::Format::JsonPointer);
            AZStd::vector<AZStd::string> tokens;
            for (int step = 0; step < 40; ++step)
            {
                if (!tokens.empty() && next(3) == 0)
                {
                    path.Pop();
                    tokens.pop_back();
                }
                else
                {
                    AZStd::string token;
                    const size_t length = next(7);
                    for (size_t i = 0; i < length; ++i)
                    {
                        token += alphabet[next(AZ_ARRAY_SIZE(alphabet))];
                    }
                    path.Push(token);
                    tokens.push_back(token);
                }

                AZStd::string expected;
                AZStd::vector<AZStd::string> nonEmptyTokens;
                for (const AZStd::string& token : tokens)
                {
                    if (!token.empty())
                    {
                        expected += '/';
                        expected += EncodeReferenceToken(token);
                        nonEmptyTokens.push_back(token);
                    }
                }
                ASSERT_EQ(AZStd::string_view(expected), path.Get()) << "sequence " << sequence << " step " << step;

                const AZStd::string text(path.Get());
                rapidjson::Pointer pointer(text.c_str(), text.size());
                ASSERT_TRUE(pointer.IsValid()) << text.c_str();
                ASSERT_EQ(nonEmptyTokens.size(), pointer.GetTokenCount()) << text.c_str();
                for (size_t i = 0; i < nonEmptyTokens.size(); ++i)
                {
                    const rapidjson::Pointer::Token& parsed = pointer.GetTokens()[i];
                    EXPECT_EQ(AZStd::string_view(nonEmptyTokens[i]), AZStd::string_view(parsed.name, parsed.length)) << text.c_str();
                }
            }
        }
    }
} // namespace JsonSerializationTests
