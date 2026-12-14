/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once
#include <AzCore/Component/ComponentApplicationBus.h>
#include <AzCore/RTTI/BehaviorContext.h>
#include <AzCore/UnitTest/TestTypes.h>
#include <AzTest/AzTest.h>

namespace ScriptCanvasUnitTest
{
    class ScriptCanvasUnitTestFixture
        : public UnitTest::LeakDetectionFixture
    {
    };

    //! Answers ComponentApplicationBus requests with the given behavior context (and serialize context, if given), for code under
    //! test that looks them up there.
    class BehaviorContextApplicationHandler
        : public AZ::ComponentApplicationBus::Handler
    {
    public:
        AZ::BehaviorContext* m_behaviorContext = nullptr;
        AZ::SerializeContext* m_serializeContext = nullptr;

        // ComponentApplicationBus
        AZ::ComponentApplication* GetApplication() override { return nullptr; }
        void RegisterComponentDescriptor(const AZ::ComponentDescriptor*) override {}
        void UnregisterComponentDescriptor(const AZ::ComponentDescriptor*) override {}
        void RegisterEntityAddedEventHandler(AZ::EntityAddedEvent::Handler&) override {}
        void RegisterEntityRemovedEventHandler(AZ::EntityRemovedEvent::Handler&) override {}
        void RegisterEntityActivatedEventHandler(AZ::EntityActivatedEvent::Handler&) override {}
        void RegisterEntityDeactivatedEventHandler(AZ::EntityDeactivatedEvent::Handler&) override {}
        void SignalEntityActivated(AZ::Entity*) override {}
        void SignalEntityDeactivated(AZ::Entity*) override {}
        bool AddEntity(AZ::Entity*) override { return true; }
        bool RemoveEntity(AZ::Entity*) override { return true; }
        bool DeleteEntity(const AZ::EntityId&) override { return true; }
        AZ::Entity* FindEntity(const AZ::EntityId&) override { return nullptr; }
        AZ::SerializeContext* GetSerializeContext() override { return m_serializeContext; }
        AZ::BehaviorContext* GetBehaviorContext() override { return m_behaviorContext; }
        AZ::JsonRegistrationContext* GetJsonRegistrationContext() override { return nullptr; }
        const char* GetEngineRoot() const override { return nullptr; }
        const char* GetExecutableFolder() const override { return nullptr; }
        void QueryApplicationType(AZ::ApplicationTypeQuery& /*appType*/) const override {}
        void EnumerateEntities(const EntityCallback& /*callback*/) override {}

        void Init(AZ::BehaviorContext* behaviorContext, AZ::SerializeContext* serializeContext = nullptr)
        {
            m_behaviorContext = behaviorContext;
            m_serializeContext = serializeContext;
        }

        void Activate()
        {
            AZ::ComponentApplicationBus::Handler::BusConnect();
        }

        void Deactivate()
        {
            AZ::ComponentApplicationBus::Handler::BusDisconnect();
        }
    };

    #if AZ_TRAIT_USE_PLATFORM_SIMD_NEON
    MATCHER_P(IsClose, expected, "")
    {
        constexpr float tolerance = 0.001f;
        return arg.IsClose(expected, tolerance);
    }
    #endif // AZ_TRAIT_USE_PLATFORM_SIMD_NEON
}
