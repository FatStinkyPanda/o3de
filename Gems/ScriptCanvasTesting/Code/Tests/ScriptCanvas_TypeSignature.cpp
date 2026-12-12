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
        if (method && ScriptCanvas::IsExposable(*method).IsSuccess() && !ReferenceCanBuildSignature(*behaviorContext, *method))
        {
            ++referenceNotBuildable;
        }
        else if (method && ScriptCanvas::IsExposable(*method).IsSuccess())
        {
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
            if (!ReferenceCanBuildSignature(*behaviorContext, *method))
            {
                ++referenceNotBuildable;
                continue;
            }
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
        " reference datums cannot be built)\n", methods, comparedTypes, notExposable, referenceNotBuildable);
    // the comparison must have covered the reflected API, including the string-parameter rule
    EXPECT_GT(methods, 500u);
    EXPECT_TRUE(sawStringParameter);
}
