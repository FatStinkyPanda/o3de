/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */


#include <Tests/Framework/ScriptCanvasUnitTestFixture.h>

#include <AzCore/Asset/AssetManager.h>
#include <AzCore/Component/ComponentApplication.h>
#include <AzCore/Memory/PoolAllocator.h>
#include <Builder/ScriptCanvasBuilderComponent.h>
#include <ScriptCanvas/Utils/BehaviorContextUtils.h>

namespace ScriptCanvasUnitTest
{
    namespace ScriptCanvasBuilderComponentUnitTestStructures
    {
        //! Keeps the analysis fingerprint the builder registers.
        class BuilderRegistrationHandler
            : public AssetBuilderSDK::AssetBuilderBus::Handler
        {
        public:
            AZStd::string m_fingerprint;

            // AssetBuilderBus
            void RegisterBuilderInformation(const AssetBuilderSDK::AssetBuilderDesc& desc) override
            {
                m_fingerprint = desc.m_analysisFingerprint;
            }
        };
    };

    class ScriptCanvasScriptCanvasBuilderComponentUnitTestFixture
        : public ScriptCanvasUnitTestFixture
    {
    protected:
        AZ::BehaviorContext* m_behaviorContext;
        AZ::SerializeContext* m_serializeContext;
        BehaviorContextApplicationHandler m_applicationHandler;
        ScriptCanvasBuilderComponentUnitTestStructures::BuilderRegistrationHandler m_registrationHandler;

        void SetUp() override
        {
            ScriptCanvasUnitTestFixture::SetUp();

            m_serializeContext = aznew AZ::SerializeContext();
            m_behaviorContext = aznew AZ::BehaviorContext();

            m_applicationHandler.Init(m_behaviorContext, m_serializeContext);
            m_applicationHandler.Activate();
            m_registrationHandler.BusConnect();

            AZ::Data::AssetManager::Descriptor desc;
            AZ::Data::AssetManager::Create(desc);
        };

        void TearDown() override
        {
            AZ::Data::AssetManager::Destroy();

            m_registrationHandler.BusDisconnect();
            m_applicationHandler.Deactivate();

            delete m_behaviorContext;
            delete m_serializeContext;

            ScriptCanvasUnitTestFixture::TearDown();
        };

        //! The analysis fingerprint the builder registers when it is activated with the current behavior context.
        AZStd::string ActivateAndGetFingerprint()
        {
            ScriptCanvasBuilder::PluginComponent pluginComponent;
            pluginComponent.Activate();
            pluginComponent.Deactivate();
            return m_registrationHandler.m_fingerprint;
        }
    };

    TEST_F(ScriptCanvasScriptCanvasBuilderComponentUnitTestFixture, Activate_FingerprintEndsWithTheBehaviorContextFingerprint)
    {
        const AZStd::string fingerprint = ActivateAndGetFingerprint();
        const size_t splitterPos = fingerprint.find_last_of('|');
        ASSERT_NE(fingerprint.npos, splitterPos);
        const AZ::u64 behaviorContextFingerprint = AZStd::stoull(fingerprint.substr(splitterPos + 1));
        EXPECT_EQ(static_cast<AZ::u64>(ScriptCanvas::BehaviorContextUtils::GenerateFingerprintForBehaviorContext()), behaviorContextFingerprint);
    }

    // The fingerprint is how script canvas assets are analyzed again when what the behavior context exposes changes.
    TEST_F(ScriptCanvasScriptCanvasBuilderComponentUnitTestFixture, Activate_BehaviorContextGainsAMethod_FingerprintChanges)
    {
        const AZStd::string fingerprintBefore = ActivateAndGetFingerprint();
        m_behaviorContext->Method("ScriptCanvasBuilderComponentTestMethod", []() {});
        const AZStd::string fingerprintAfter = ActivateAndGetFingerprint();
        EXPECT_NE(fingerprintBefore, fingerprintAfter);
    }
}
