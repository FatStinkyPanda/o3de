/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/IO/ByteContainerStream.h>
#include <AzCore/Name/NameDictionary.h>
#include <AzCore/Settings/SettingsRegistryImpl.h>
#include <AzCore/Settings/SettingsRegistryMergeUtils.h>
#include <AzCore/Settings/SettingsRegistryOriginTracker.h>
#include <AzCore/UnitTest/TestTypes.h>
#include <AzCore/std/containers/vector.h>
#include <AzCore/std/string/string.h>

#include <cstring>
#include <limits>

namespace UnitTest
{
    namespace
    {
        // The JSON text DumpSettingsRegistryToStream gives for a key: what SettingsRegistryOriginTracker stored for every
        // scalar before it wrote null, booleans, integers and strings directly.
        AZStd::string ReferenceValueText(AZ::SettingsRegistryInterface& registry, AZStd::string_view key)
        {
            AZStd::string text;
            AZ::IO::ByteContainerStream stringWriter(&text);
            AZ::SettingsRegistryMergeUtils::DumperSettings dumperSettings;
            dumperSettings.m_prettifyOutput = false;
            EXPECT_TRUE(AZ::SettingsRegistryMergeUtils::DumpSettingsRegistryToStream(registry, key, stringWriter, dumperSettings));
            return text;
        }

        // The value the tracker recorded for the most recent origin of the key.
        AZStd::string TrackedValueText(const AZ::SettingsRegistryOriginTracker& tracker, AZStd::string_view key)
        {
            AZStd::string text = "<no origin>";
            tracker.VisitOrigins(key, [&text, key](const AZ::SettingsRegistryOriginTracker::SettingsRegistryOrigin& origin)
            {
                if (origin.m_settingsKey != key)
                {
                    return true; // a child key; keep looking for the key itself
                }
                text = origin.m_settingsValue.has_value() ? *origin.m_settingsValue : AZStd::string("<removed>");
                return false; // most recent first
            });
            return text;
        }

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

    class SettingsRegistryOriginValueFixture : public LeakDetectionFixture
    {
    protected:
        // The tracker's DOM paths use AZ::Name, as in SettingsRegistryOriginTrackerTests.
        SettingsRegistryOriginValueFixture()
        {
            if (!AZ::NameDictionary::IsReady())
            {
                AZ::NameDictionary::Create();
                m_createdNameDictionary = true;
            }
        }
        ~SettingsRegistryOriginValueFixture() override
        {
            if (m_createdNameDictionary)
            {
                AZ::NameDictionary::Destroy();
            }
        }

        void SetUp() override
        {
            LeakDetectionFixture::SetUp();
            m_registry = AZStd::make_unique<AZ::SettingsRegistryImpl>();
            m_tracker = AZStd::make_unique<AZ::SettingsRegistryOriginTracker>(*m_registry);
        }
        void TearDown() override
        {
            m_tracker.reset();
            m_registry.reset();
            LeakDetectionFixture::TearDown();
        }

        AZStd::string NextKey() { return AZStd::string::format("/OriginValues/k%zu", m_keys.size()); }

        void ExpectAllMatchReference(size_t expectedCount)
        {
            EXPECT_EQ(m_keys.size(), expectedCount);
            for (const AZStd::string& key : m_keys)
            {
                const AZStd::string expected = ReferenceValueText(*m_registry, key);
                const AZStd::string actual = TrackedValueText(*m_tracker, key);
                EXPECT_EQ(actual, expected) << "key " << key.c_str();
            }
        }

        AZStd::unique_ptr<AZ::SettingsRegistryImpl> m_registry;
        AZStd::unique_ptr<AZ::SettingsRegistryOriginTracker> m_tracker;
        AZStd::vector<AZStd::string> m_keys;
        bool m_createdNameDictionary = false;
    };

    TEST_F(SettingsRegistryOriginValueFixture, StringValues_MatchTheDumpedText)
    {
        AZStd::vector<AZStd::string> values = {
            "", "plain", R"(with "quotes" and \ backslash)", "\n\t\r\b\f", "/slash", "\xC3\xA9\xE6\xBC\xA2\xF0\x9F\x98\x80",
            "\xFF\xFE", "\x80", "\xC0\xAF", "\xED\xA0\x80", AZStd::string(5000, 'x'),
        };
        AZStd::string controls;
        for (int c = 1; c < 0x20; ++c)
        {
            controls.push_back(static_cast<char>(c));
        }
        values.push_back(controls);
        values.push_back(AZStd::string("a\0b", 3)); // embedded NUL
        SplitMix64 random(0x5E77135ull);
        for (int i = 0; i < 500; ++i)
        {
            AZStd::string bytes;
            const AZ::u64 length = random.Next() % 21;
            for (AZ::u64 j = 0; j < length; ++j)
            {
                bytes.push_back(static_cast<char>(random.Next() & 0xFF));
            }
            values.push_back(bytes);
        }
        for (const AZStd::string& value : values)
        {
            m_keys.push_back(NextKey());
            ASSERT_TRUE(m_registry->Set(m_keys.back(), AZStd::string_view(value)));
        }
        ExpectAllMatchReference(values.size());
    }

    TEST_F(SettingsRegistryOriginValueFixture, IntegerBooleanAndDoubleValues_MatchTheDumpedText)
    {
        const AZ::s64 signedValues[] = { 0, 1, -1, 42, -42, std::numeric_limits<AZ::s64>::min(), std::numeric_limits<AZ::s64>::max() };
        const AZ::u64 unsignedValues[] = { 0, 1, static_cast<AZ::u64>(std::numeric_limits<AZ::s64>::max()) + 1,
                                           std::numeric_limits<AZ::u64>::max() };
        const double doubleValues[] = { 0.0, -0.0, 0.1, 1e300, -1e-300, 5e-324, 123456789.125 };
        size_t count = 0;
        for (AZ::s64 v : signedValues) { m_keys.push_back(NextKey()); ASSERT_TRUE(m_registry->Set(m_keys.back(), v)); ++count; }
        for (AZ::u64 v : unsignedValues) { m_keys.push_back(NextKey()); ASSERT_TRUE(m_registry->Set(m_keys.back(), v)); ++count; }
        for (double v : doubleValues) { m_keys.push_back(NextKey()); ASSERT_TRUE(m_registry->Set(m_keys.back(), v)); ++count; }
        for (bool v : { true, false }) { m_keys.push_back(NextKey()); ASSERT_TRUE(m_registry->Set(m_keys.back(), v)); ++count; }
        SplitMix64 random(0x1D7E6E85ull);
        for (int i = 0; i < 300; ++i)
        {
            m_keys.push_back(NextKey()); ASSERT_TRUE(m_registry->Set(m_keys.back(), static_cast<AZ::s64>(random.Next()))); ++count;
            m_keys.push_back(NextKey()); ASSERT_TRUE(m_registry->Set(m_keys.back(), random.Next() | (1ull << 63))); ++count;
            AZ::u64 bits = random.Next();
            double d;
            memcpy(&d, &bits, sizeof(d));
            if (d == d && d - d == 0.0) // finite
            {
                m_keys.push_back(NextKey()); ASSERT_TRUE(m_registry->Set(m_keys.back(), d)); ++count;
            }
        }
        ExpectAllMatchReference(count);
    }

    TEST_F(SettingsRegistryOriginValueFixture, MergedScalarsIncludingNull_MatchTheDumpedText)
    {
        // Values arriving through a JSON merge: escapes decoded by the parser, a null, and numbers of each kind.
        constexpr AZStd::string_view patch = R"([
            { "op": "add", "path": "/Merged", "value": {} },
            { "op": "add", "path": "/Merged/s", "value": "esc \" \\ \u0000 \u001f )" "\xC3\xA9 \xF0\x9F\x98\x80" R"(" },
            { "op": "add", "path": "/Merged/n", "value": null },
            { "op": "add", "path": "/Merged/i", "value": -9223372036854775808 },
            { "op": "add", "path": "/Merged/u", "value": 18446744073709551615 },
            { "op": "add", "path": "/Merged/d", "value": 2.5e-7 },
            { "op": "add", "path": "/Merged/b", "value": true }
        ])";
        ASSERT_TRUE(m_registry->MergeSettings(patch, AZ::SettingsRegistryInterface::Format::JsonPatch));
        for (const char* key : { "/Merged/s", "/Merged/n", "/Merged/i", "/Merged/u", "/Merged/d", "/Merged/b" })
        {
            m_keys.push_back(key);
        }
        ExpectAllMatchReference(6);
    }
} // namespace UnitTest
