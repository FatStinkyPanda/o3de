/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/Component/ComponentApplication.h>
#include <AzCore/Jobs/JobManagerComponent.h>
#include <AzCore/Memory/PoolAllocator.h>

#include <AzTest/AzTest.h>

#include <Translation/TranslationBus.h>
#include <Translation/TranslationDatabase.h>
#include <AzCore/Asset/AssetManagerBus.h>
#include <AzCore/Component/TickBus.h>

class GraphCanvasTranslationTests : public ::testing::Test
{
protected:

        void SetUp() override
        {
            AZ::ComponentApplication::Descriptor appDesc;
            appDesc.m_memoryBlocksByteSize = 20 * 1024 * 1024;
            appDesc.m_recordingMode = AZ::Debug::AllocationRecords::Mode::RECORD_NO_RECORDS;

            AZ::ComponentApplication::StartupParameters startupParameters;
            startupParameters.m_loadSettingsRegistry = false;
            m_app.Create(appDesc, startupParameters);
        }

        void TearDown() override
        {
            m_app.Destroy();
        }

        AZ::ComponentApplication m_app;

};

TEST_F(GraphCanvasTranslationTests, TranslationKey)
{
    GraphCanvas::TranslationKey key1("Constructed");
    EXPECT_STRCASEEQ(key1.ToString().c_str(), "Constructed");

    GraphCanvas::TranslationKey key2;

    // Test key assignment
    key2 = "START";
    EXPECT_EQ(key2, "START");

    // Test key concatenation with const char*
    key2 << "TEST";
    EXPECT_EQ(key2, "START.TEST");

    // Test key concatenation with AZStd::string
    AZStd::string test1 = "STRING";
    key2 << test1;
    EXPECT_EQ(key2, "START.TEST.STRING");

    // Test clear
    key2.clear();
    EXPECT_EQ(key2, "");

    // Test Key assignment into AZStd::string
    key2 << "NEW";
    AZStd::string test2 = key2;
    EXPECT_STRCASEEQ(test2.c_str(), key2.ToString().c_str());

    GraphCanvas::TranslationKey key3 = key2;

    // Compare Key to Key
    EXPECT_EQ(key2, key3);

    // Compare Key to const char*
    EXPECT_EQ(key3, "NEW");
}

namespace
{
    // Counts the catalog enumerations that the translation database's reloads make.
    class EnumerationCounter : public AZ::Data::AssetCatalogRequestBus::Handler
    {
    public:
        EnumerationCounter() { BusConnect(); }
        ~EnumerationCounter() override { BusDisconnect(); }

        void EnumerateAssets(
            AZ::Data::AssetCatalogRequests::BeginAssetEnumerationCB,
            AZ::Data::AssetCatalogRequests::AssetEnumerationCB,
            AZ::Data::AssetCatalogRequests::EndAssetEnumerationCB) override
        {
            ++m_enumerations;
        }

        int m_enumerations = 0;
    };
}

// Restore runs for every translation asset that is added, changed or removed; the reloads it queues before the next tick
// are one reload, and a Restore after that reload has started queues another.
TEST_F(GraphCanvasTranslationTests, Restore_SeveralBeforeTheQueuedReloadRuns_OneCatalogEnumeration)
{
    EnumerationCounter counter;
    GraphCanvas::TranslationDatabase database;

    for (int i = 0; i < 5; ++i)
    {
        database.Restore();
    }
    AZ::TickBus::ExecuteQueuedEvents();
    EXPECT_EQ(1, counter.m_enumerations);

    database.Restore();
    database.Restore();
    AZ::TickBus::ExecuteQueuedEvents();
    EXPECT_EQ(2, counter.m_enumerations);

    // a reload queued by a database that is gone still runs safely
    {
        GraphCanvas::TranslationDatabase shortLived;
        shortLived.Restore();
    }
    AZ::TickBus::ExecuteQueuedEvents();
    EXPECT_EQ(3, counter.m_enumerations);
}
