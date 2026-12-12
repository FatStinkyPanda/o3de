/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <Source/Framework/ScriptCanvasTestFixture.h>

#include <AzCore/Component/ComponentApplicationBus.h>
#include <AzCore/RTTI/BehaviorContext.h>
#include <ScriptCanvas/Core/Contracts/MethodOverloadContract.h>
#include <ScriptCanvas/Libraries/Core/Method.h>
#include <ScriptCanvas/Utils/BehaviorContextUtils.h>
#include <AzCore/RTTI/AttributeReader.h>
#include <AzCore/Script/ScriptContextAttributes.h>
#include <AzFramework/Asset/SimpleAsset.h>
#include <ScriptCanvas/Core/Datum.h>

using namespace ScriptCanvasTests;

namespace
{
    // Whether ToSignature can build the default datum of a type: a behavior-context object type is constructed by
    // BehaviorContextObject::InvokeConstructor, which needs a GenericConstructorOverride, a constructor taking only the
    // object, or a default constructor. Without one, a small object is copied from an uninitialized buffer (an existing
    // defect of building such datums, met by the reference only; ToTypeSignature builds no datum).
    bool ReferenceCanBuildDefaultDatum(const AZ::BehaviorContext& behaviorContext, const AZ::TypeId& typeId)
    {
        const ScriptCanvas::Data::Type type = ScriptCanvas::Data::FromAZType(typeId);
        if (type.GetType() != ScriptCanvas::Data::eType::BehaviorContextObject)
        {
            return true;
        }
        auto classIter = behaviorContext.m_typeToClassMap.find(type.GetAZType());
        if (classIter == behaviorContext.m_typeToClassMap.end() || !classIter->second)
        {
            return true; // no class: the datum stays empty, nothing is constructed
        }
        const AZ::BehaviorClass& behaviorClass = *classIter->second;
        if (behaviorClass.m_defaultConstructor || AZ::FindAttribute(AZ::Script::Attributes::GenericConstructorOverride, behaviorClass.m_attributes))
        {
            return true;
        }
        for (const AZ::BehaviorMethod* constructor : behaviorClass.m_constructors)
        {
            if (constructor && constructor->GetNumArguments() == 1)
            {
                return true;
            }
        }
        return false;
    }

    bool ReferenceCanBuildSignature(const AZ::BehaviorContext& behaviorContext, const AZ::BehaviorMethod& method)
    {
        for (size_t i = 0; i < method.GetNumArguments(); ++i)
        {
            const AZ::BehaviorParameter* argument = method.GetArgument(i);
            if (argument && !AZ::BehaviorContextHelper::IsStringParameter(*argument)
                && !ReferenceCanBuildDefaultDatum(behaviorContext, argument->m_typeId))
            {
                return false;
            }
        }
        if (method.HasResult() && method.GetResult())
        {
            for (const AZ::TypeId& type : ScriptCanvas::BehaviorContextUtils::GetUnpackedTypes(method.GetResult()->m_typeId))
            {
                if (!ReferenceCanBuildDefaultDatum(behaviorContext, type))
                {
                    return false;
                }
            }
        }
        return true;
    }

    // ToTypeSignature(method) must give exactly the types of the datums that ToSignature(method) builds.
    void ExpectSameTypes(const AZ::BehaviorMethod& method, const char* where, size_t& comparedTypes)
    {
        const ScriptCanvas::Grammar::FunctionPrototype full = ScriptCanvas::ToSignature(method);
        const ScriptCanvas::TypeSignature types = ScriptCanvas::ToTypeSignature(method);

        ASSERT_EQ(types.m_inputs.size(), full.m_inputs.size()) << where << " " << method.m_name.c_str();
        for (size_t i = 0; i < full.m_inputs.size(); ++i)
        {
            EXPECT_TRUE(types.m_inputs[i] == full.m_inputs[i]->m_datum.GetType())
                << where << " " << method.m_name.c_str() << " input " << i;
        }
        ASSERT_EQ(types.m_outputs.size(), full.m_outputs.size()) << where << " " << method.m_name.c_str();
        for (size_t i = 0; i < full.m_outputs.size(); ++i)
        {
            EXPECT_TRUE(types.m_outputs[i] == full.m_outputs[i]->m_datum.GetType())
                << where << " " << method.m_name.c_str() << " output " << i;
        }
        comparedTypes += full.m_inputs.size() + full.m_outputs.size();
    }
}

TEST_F(ScriptCanvasTestFixture, TypeSignature_MatchesTheDatumTypesOfToSignature_ForEveryExposableMethod)
{
    AZ::BehaviorContext* behaviorContext = nullptr;
    AZ::ComponentApplicationBus::BroadcastResult(behaviorContext, &AZ::ComponentApplicationRequests::GetBehaviorContext);
    ASSERT_NE(behaviorContext, nullptr);

    // The population ToSignature serves: methods Script Canvas can expose (IsExposable), as node and overload set-up only
    // ever meets those. (Building datums for every reflected method also reaches types Script Canvas cannot hold.)
    size_t methods = 0;
    size_t notExposable = 0;
    size_t referenceNotBuildable = 0;
    size_t comparedTypes = 0;
    bool sawStringParameter = false;
    for (const auto& [name, method] : behaviorContext->m_methods)
    {
        if (method && ScriptCanvas::IsExposable(*method).IsSuccess())
        {
            referenceNotBuildable += ReferenceCanBuildSignature(*behaviorContext, *method) ? 0 : 1;
            ExpectSameTypes(*method, "global", comparedTypes);
            ++methods;
        }
        else if (method)
        {
            ++notExposable;
        }
    }
    for (const auto& [className, behaviorClass] : behaviorContext->m_classes)
    {
        if (!behaviorClass)
        {
            continue;
        }
        for (const auto& [methodName, method] : behaviorClass->m_methods)
        {
            if (!method)
            {
                continue;
            }
            if (!ScriptCanvas::IsExposable(*method).IsSuccess())
            {
                ++notExposable;
                continue;
            }
            // methods whose default datums have no value (classes without a usable constructor) are compared too: their
            // datums are empty but typed
            referenceNotBuildable += ReferenceCanBuildSignature(*behaviorContext, *method) ? 0 : 1;
            ExpectSameTypes(*method, className.c_str(), comparedTypes);
            ++methods;
            for (size_t i = 0; i < method->GetNumArguments(); ++i)
            {
                const AZ::BehaviorParameter* argument = method->GetArgument(i);
                sawStringParameter = sawStringParameter || (argument && AZ::BehaviorContextHelper::IsStringParameter(*argument));
            }
        }
    }
    printf("TypeSignature: %zu exposable methods, %zu parameter and result types compared (%zu methods not exposable, %zu whose"
        " datums have no default value, compared as well)\n", methods, comparedTypes, notExposable, referenceNotBuildable);
    // the comparison must have covered the reflected API, including the string-parameter rule
    EXPECT_GT(methods, 500u);
    EXPECT_TRUE(sawStringParameter);
}

TEST_F(ScriptCanvasTestFixture, DefaultDatumOfClassWithoutConstructor_IsEmptyAndKeepsItsType)
{
    // A behavior-context class with no constructor taking only the object and no default constructor has no default
    // value: its default datum must be empty (as for a type without a behavior-context class), never built from an
    // uninitialized buffer.
    AZ::BehaviorContext* behaviorContext = nullptr;
    AZ::ComponentApplicationBus::BroadcastResult(behaviorContext, &AZ::ComponentApplicationRequests::GetBehaviorContext);
    ASSERT_NE(behaviorContext, nullptr);
    const AZ::TypeId typeId = azrtti_typeid<AzFramework::SimpleAssetReferenceBase>();
    ASSERT_NE(behaviorContext->m_typeToClassMap.find(typeId), behaviorContext->m_typeToClassMap.end());
    ASSERT_FALSE(ReferenceCanBuildDefaultDatum(*behaviorContext, typeId)) << "precondition: the class has no usable constructor";

    const ScriptCanvas::Data::Type type = ScriptCanvas::Data::FromAZType(typeId);
    ScriptCanvas::Datum datum(type, ScriptCanvas::Datum::eOriginality::Original);
    EXPECT_TRUE(datum.Empty());
    EXPECT_TRUE(datum.GetType() == type);
}

namespace TypeSignatureTestTypes
{
    // A copyable class with no default constructor and no constructor reflected to the behavior context: a datum can hold
    // a copy of a value of it, but no default object of it can be made.
    struct CopyOnlyValue
    {
        AZ_TYPE_INFO(CopyOnlyValue, "{6E0B4B57-2F1D-4C47-9C61-0C8B7A3E5D21}");
        AZ_CLASS_ALLOCATOR(CopyOnlyValue, AZ::SystemAllocator);

        explicit CopyOnlyValue(int value)
            : m_value(value)
        {
        }

        int m_value;

        static void Reflect(AZ::ReflectContext* context)
        {
            if (auto behaviorContext = azrtti_cast<AZ::BehaviorContext*>(context))
            {
                behaviorContext->Class<CopyOnlyValue>()->Property("value", BehaviorValueGetter(&CopyOnlyValue::m_value), nullptr);
            }
        }
    };

    struct ScopedReflection
    {
        explicit ScopedReflection(AZ::BehaviorContext& behaviorContext)
            : m_behaviorContext(behaviorContext)
        {
            CopyOnlyValue::Reflect(&m_behaviorContext);
        }

        ~ScopedReflection()
        {
            m_behaviorContext.EnableRemoveReflection();
            CopyOnlyValue::Reflect(&m_behaviorContext);
            m_behaviorContext.DisableRemoveReflection();
        }

        AZ::BehaviorContext& m_behaviorContext;
    };
} // namespace TypeSignatureTestTypes

TEST_F(ScriptCanvasTestFixture, EmptyClassDatum_ReadsAndCopiesAsEmpty)
{
    // An empty datum of a behavior-context class (no default value exists) is read and copied as empty and typed.
    const ScriptCanvas::Data::Type type = ScriptCanvas::Data::FromAZType(azrtti_typeid<AzFramework::SimpleAssetReferenceBase>());
    ScriptCanvas::Datum empty(type, ScriptCanvas::Datum::eOriginality::Original);
    ASSERT_TRUE(empty.Empty());

    EXPECT_TRUE(empty.ToAny().empty());
    EXPECT_EQ(empty.GetAs<AzFramework::SimpleAssetReferenceBase>(), nullptr);

    ScriptCanvas::Datum shallowCopy(empty);
    EXPECT_TRUE(shallowCopy.Empty());
    EXPECT_TRUE(shallowCopy.GetType() == type);

    ScriptCanvas::Datum deepCopy;
    deepCopy.DeepCopyDatum(empty);
    EXPECT_TRUE(deepCopy.Empty());
    EXPECT_TRUE(deepCopy.GetType() == type);
    EXPECT_TRUE(deepCopy.ToAny().empty());
}

TEST_F(ScriptCanvasTestFixture, DeepCopyOfClassWithoutDefaultConstructor_CopiesTheValue)
{
    // A deep copy of a held value of a class with no default object is a new object equal to the source (made by the
    // class's copy constructor, since there is no default object to load a serialized copy into).
    using TypeSignatureTestTypes::CopyOnlyValue;
    AZ::BehaviorContext* behaviorContext = nullptr;
    AZ::ComponentApplicationBus::BroadcastResult(behaviorContext, &AZ::ComponentApplicationRequests::GetBehaviorContext);
    ASSERT_NE(behaviorContext, nullptr);
    TypeSignatureTestTypes::ScopedReflection reflection(*behaviorContext);
    const AZ::TypeId typeId = azrtti_typeid<CopyOnlyValue>();
    ASSERT_FALSE(ReferenceCanBuildDefaultDatum(*behaviorContext, typeId)) << "precondition: no default object can be made";

    const ScriptCanvas::Data::Type type = ScriptCanvas::Data::FromAZType(typeId);
    ASSERT_EQ(type.GetType(), ScriptCanvas::Data::eType::BehaviorContextObject);

    ScriptCanvas::Datum noDefault(type, ScriptCanvas::Datum::eOriginality::Original);
    EXPECT_TRUE(noDefault.Empty());

    const CopyOnlyValue value(42);
    ScriptCanvas::Datum source(type, ScriptCanvas::Datum::eOriginality::Original, &value, typeId);
    ASSERT_FALSE(source.Empty());
    ASSERT_NE(source.GetAs<CopyOnlyValue>(), nullptr);
    EXPECT_NE(source.GetAs<CopyOnlyValue>(), &value);
    EXPECT_EQ(source.GetAs<CopyOnlyValue>()->m_value, 42);

    ScriptCanvas::Datum deepCopy;
    deepCopy.DeepCopyDatum(source);
    ASSERT_FALSE(deepCopy.Empty());
    ASSERT_NE(deepCopy.GetAs<CopyOnlyValue>(), nullptr);
    EXPECT_NE(deepCopy.GetAs<CopyOnlyValue>(), source.GetAs<CopyOnlyValue>());
    EXPECT_EQ(deepCopy.GetAs<CopyOnlyValue>()->m_value, 42);
}

