/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <ScriptCanvas/ScriptCanvasAPI.h>

#include <AzCore/RTTI/BehaviorContext.h>
#include <ScriptCanvas/Core/Core.h>
#include <ScriptCanvas/Core/MethodConfiguration.h>
#include <ScriptCanvas/Data/Data.h>

namespace ScriptCanvas
{
    class BehaviorContextUtils
    {
    public:
        SCRIPTCANVAS_API static bool FindClass(const AZ::BehaviorMethod*& outMethod, const AZ::BehaviorClass*& outClass, AZStd::string_view className, AZStd::string_view methodName, PropertyStatus propertyStatus = PropertyStatus::None, AZStd::string* outPrettyClassName = nullptr, bool warnOnMissing = true);
        SCRIPTCANVAS_API static bool FindEBus(const AZ::BehaviorEBus*& outEBus, AZStd::string_view ebusName, bool warnOnMissing = true);
        SCRIPTCANVAS_API static bool FindExplicitOverload(const AZ::BehaviorMethod*& outMethod, const AZ::BehaviorClass*& outClass, AZStd::string_view className, AZStd::string_view methodName, AZStd::string* outPrettyClassName = nullptr);
        SCRIPTCANVAS_API static AZStd::string FindExposedMethodName(const AZ::BehaviorMethod& method, const AZ::BehaviorClass* behaviorClass);
        SCRIPTCANVAS_API static bool FindEvent(const AZ::BehaviorMethod*& outMethod, AZStd::string_view ebusName, AZStd::string_view eventName, EventType* outEventType = nullptr, bool warnOnMissing = true);
        SCRIPTCANVAS_API static bool FindEvent(const AZ::BehaviorMethod*& outMethod, const AZ::BehaviorEBus* const ebus, AZStd::string_view eventName, EventType* outEventType = nullptr, bool warnOnMissing = true);
        SCRIPTCANVAS_API static bool FindFree(const AZ::BehaviorMethod*& outMethod, AZStd::string_view methodName, bool warnOnMissing = true);

        SCRIPTCANVAS_API static size_t GenerateFingerprintForBehaviorContext();
        SCRIPTCANVAS_API static size_t GenerateFingerprintForMethod(const MethodType& methodType, const AZStd::string& className, const AZStd::string& methodName);

        SCRIPTCANVAS_API static AZStd::pair<const AZ::BehaviorMethod*, const AZ::BehaviorClass*> GetCheck(const AZ::BehaviorMethod& method);

        SCRIPTCANVAS_API static AZ::EBusAddressPolicy GetEBusAddressPolicy(const AZ::BehaviorEBus& ebus);
        SCRIPTCANVAS_API static AZ::EBusAddressPolicy GetEBusAddressPolicyByUuid(AZ::Uuid addressTypeUuid);
        SCRIPTCANVAS_API static AZ::BehaviorMethod* GetEventMethod(const AZ::BehaviorEBus& ebus, const AZ::BehaviorEBusEventSender& ebusEventSender);
        SCRIPTCANVAS_API static EventType GetEventType(const AZ::BehaviorEBus& ebus);

        SCRIPTCANVAS_API static void* ConstructTuple(const AZ::TypeId& typeID);
        SCRIPTCANVAS_API static AZStd::pair<void*, AZ::BehaviorContext*> ConstructTupleGetContext(const AZ::TypeId& typeID);
        SCRIPTCANVAS_API static AZStd::vector<AZ::TypeId> GetUnpackedTypes(const AZ::TypeId& typeID);

        SCRIPTCANVAS_API static void HashCombineClasses(size_t& outHash, const AZStd::unordered_map<AZStd::string, AZ::BehaviorClass*>* const unsortedClasses);
        SCRIPTCANVAS_API static void HashCombineEBuses(size_t& outHash, const AZStd::unordered_map<AZStd::string, AZ::BehaviorEBus*>* const unsortedEBuses);
        SCRIPTCANVAS_API static void HashCombineEvents(size_t& outHash, const AZ::BehaviorEBus* const ebus);
        SCRIPTCANVAS_API static void HashCombineMethods(size_t& outHash, const AZStd::unordered_map<AZStd::string, AZ::BehaviorMethod*>* const unsortedMethods);
        SCRIPTCANVAS_API static void HashCombineMethodSignature(size_t& outHash, const AZ::BehaviorMethod* const behaviorMethod);
        SCRIPTCANVAS_API static void HashCombineProperties(size_t& outHash, const AZStd::unordered_map<AZStd::string, AZ::BehaviorProperty*>* const behaviorProperties);

        SCRIPTCANVAS_API static bool IsSameDataType(const AZ::BehaviorParameter* const parameter, Data::Type dataType);
    };
} 
