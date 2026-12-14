/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/Debug/TraceMessageBus.h>
#include <AzCore/IO/Path/Path.h>
#include <AzCore/IO/SystemFile.h>
#include <AzCore/Settings/SettingsRegistryImpl.h>
#include <AzCore/Settings/SettingsRegistryMergeUtils.h>
#include <AzCore/Settings/SettingsRegistryVisitorUtils.h>
#include <AzCore/UnitTest/TestTypes.h>
#include <AzCore/std/containers/vector.h>
#include <AzCore/std/string/string.h>
#include <AzTest/Utils.h>

namespace UnitTest
{
    namespace
    {
        // AZ::SettingsRegistryMergeUtils::VisitManifestJson as it was before manifests were read without a local
        // settings registry, kept verbatim (apart from its name and the gem.json literal) as the reference the current
        // implementation must match: same callbacks in the same order, same return value, same warnings.
        bool ReferenceVisitManifestJson(const AZ::SettingsRegistryMergeUtils::ManifestCallback& gemManifestCallback,
            AZStd::string_view manifestPath, AZStd::string_view manifestObjectKey)
        {
            AZ::SettingsRegistryImpl manifestJsonRegistry;
            if (!manifestJsonRegistry.MergeSettingsFile(manifestPath, AZ::SettingsRegistryInterface::Format::JsonMergePatch))
            {
                AZ_Warning("SettingsRegistryMergeUtils", false, "Failed to merge manifest file of %.*s to local registry",
                    AZ_STRING_ARG(manifestPath));
                return false;
            }

            using FixedValueString = AZ::SettingsRegistryInterface::FixedValueString;
            FixedValueString manifestObjectName;
            if (!manifestJsonRegistry.Get(manifestObjectName, manifestObjectKey))
            {
                AZ_Warning("SettingsRegistryMergeUtils", false, "Failed to read manifest key of \"%.*s\" from manifest file of %.*s",
                    AZ_STRING_ARG(manifestObjectKey), AZ_STRING_ARG(manifestPath));
                return false;
            }

            auto manifestRootDirView = AZ::IO::PathView(manifestPath).ParentPath();
            gemManifestCallback(manifestObjectKey, manifestObjectName, manifestRootDirView.Native());

            auto VisitExternalSubdirectories = [&gemManifestCallback, &manifestJsonRegistry, manifestRootDirView]
            (const AZ::SettingsRegistryInterface::VisitArgs& visitArgs)
            {
                if (FixedValueString externalSubdirectoryPath;
                    manifestJsonRegistry.Get(externalSubdirectoryPath, visitArgs.m_jsonKeyPath))
                {
                    auto gemManifestPath = (AZ::IO::FixedMaxPath(manifestRootDirView)
                        / externalSubdirectoryPath / "gem.json").LexicallyNormal();
                    if (AZ::IO::SystemFile::Exists(gemManifestPath.c_str()))
                    {
                        ReferenceVisitManifestJson(gemManifestCallback, gemManifestPath.Native(),
                            AZ::SettingsRegistryMergeUtils::GemNameKey);
                    }
                }
                return AZ::SettingsRegistryInterface::VisitResponse::Skip;
            };

            AZ::SettingsRegistryVisitorUtils::VisitArray(manifestJsonRegistry, VisitExternalSubdirectories,
                AZ::SettingsRegistryMergeUtils::ExternalSubdirectoriesKey);

            return true;
        }

        // Everything a visit is observed to do.
        struct VisitRecord
        {
            bool m_result{};
            AZStd::vector<AZStd::string> m_events; // callbacks and warnings, in order

            bool operator==(const VisitRecord& other) const
            {
                return m_result == other.m_result && m_events == other.m_events;
            }
        };

        class WarningRecorder : public AZ::Debug::TraceMessageBus::Handler
        {
        public:
            explicit WarningRecorder(AZStd::vector<AZStd::string>& events) : m_events(events) { BusConnect(); }
            ~WarningRecorder() override { BusDisconnect(); }
            bool OnPreWarning(const char* window, const char*, int, const char*, const char* message) override
            {
                m_events.push_back(AZStd::string::format("warning [%s] %s", window, message));
                return true; // recorded; not printed
            }
        private:
            AZStd::vector<AZStd::string>& m_events;
        };

        template<class VisitFunction>
        VisitRecord Record(VisitFunction visit, AZStd::string_view manifestPath, AZStd::string_view key)
        {
            VisitRecord record;
            WarningRecorder warnings(record.m_events);
            auto callback = [&record](AZStd::string_view objectKey, AZStd::string_view objectName, AZStd::string_view rootPath)
            {
                record.m_events.push_back(AZStd::string::format("callback %.*s | %.*s | %.*s",
                    AZ_STRING_ARG(objectKey), AZ_STRING_ARG(objectName), AZ_STRING_ARG(rootPath)));
            };
            record.m_result = visit(callback, manifestPath, key);
            return record;
        }

        AZStd::string Describe(const VisitRecord& record)
        {
            AZStd::string text = record.m_result ? "true" : "false";
            for (const AZStd::string& event : record.m_events)
            {
                text += "\n  ";
                text += event;
            }
            return text;
        }

        void ExpectSameAsReference(AZStd::string_view manifestPath, AZStd::string_view key, const char* caseName,
            size_t* callbackCount = nullptr)
        {
            const VisitRecord expected = Record(ReferenceVisitManifestJson, manifestPath, key);
            const VisitRecord actual = Record(AZ::SettingsRegistryMergeUtils::VisitManifestJson, manifestPath, key);
            EXPECT_TRUE(actual == expected) << caseName << "\nexpected: " << Describe(expected).c_str()
                                            << "\nactual:   " << Describe(actual).c_str();
            if (callbackCount)
            {
                *callbackCount = 0;
                for (const AZStd::string& event : expected.m_events)
                {
                    *callbackCount += event.starts_with("callback ") ? 1 : 0;
                }
            }
        }
    }

    class VisitManifestJsonFixture : public LeakDetectionFixture
    {
    protected:
        AZ::IO::FixedMaxPath Write(const char* relativePath, AZStd::string_view content)
        {
            auto path = AZ::Test::CreateTestFile(m_folder, relativePath, content);
            EXPECT_TRUE(path.has_value()) << relativePath;
            return path.value_or(AZ::IO::FixedMaxPath{});
        }

        AZ::Test::ScopedAutoTempDirectory m_folder;
    };

    TEST_F(VisitManifestJsonFixture, MatchesReference_OnPlantedManifests)
    {
        using AZ::SettingsRegistryMergeUtils::GemNameKey;
        // Shared gems the cases point at.
        Write("gems/a/gem.json", R"({ "gem_name": "a", "external_subdirectories": [ "sub/c" ] })");
        Write("gems/a/sub/c/gem.json", R"({ "gem_name": "c" })");
        Write("gems/b/gem.json", R"({ "gem_name": "b" })");
        Write("gems/imported.json", R"({ "gem_name": "imported" })");

        struct Case { const char* m_name; const char* m_content; AZStd::string_view m_key; };
        const Case cases[] = {
            { "nested gems", R"({ "gem_name": "root", "external_subdirectories": [ "gems/a", "gems/b" ] })", GemNameKey },
            { "missing subdirectory", R"({ "gem_name": "root", "external_subdirectories": [ "gems/none", "gems/b" ] })", GemNameKey },
            { "duplicate name, last wins", R"({ "gem_name": "x", "gem_name": "y" })", GemNameKey },
            { "duplicate name, last null", R"({ "gem_name": "x", "gem_name": null })", GemNameKey },
            { "null then string", R"({ "gem_name": null, "gem_name": "z" })", GemNameKey },
            { "name is an object", R"({ "gem_name": { "a": 1 } })", GemNameKey },
            { "name object then string", R"({ "gem_name": { "a": 1 }, "gem_name": "s" })", GemNameKey },
            { "name string then object", R"({ "gem_name": "s", "gem_name": { "a": 1 } })", GemNameKey },
            { "name is a number", R"({ "gem_name": 5 })", GemNameKey },
            { "name is an array", R"({ "gem_name": [ "a" ] })", GemNameKey },
            { "name missing", R"({ "other": "a" })", GemNameKey },
            { "subdirectories is an object", R"({ "gem_name": "r", "external_subdirectories": { "x": "gems/a" } })", GemNameKey },
            { "subdirectories mixed", R"({ "gem_name": "r", "external_subdirectories": [ 1, null, { "a": 1 }, [ "gems/b" ], "gems/a", true ] })", GemNameKey },
            { "duplicate subdirectories", R"({ "gem_name": "r", "external_subdirectories": [ "gems/a" ], "external_subdirectories": [ "gems/b" ] })", GemNameKey },
            { "subdirectories then null", R"({ "gem_name": "r", "external_subdirectories": [ "gems/a" ], "external_subdirectories": null })", GemNameKey },
            { "comments and trailing commas", "{ /* c */ \"gem_name\": \"r\", // line\n \"external_subdirectories\": [ \"gems/b\", ], }", GemNameKey },
            { "text after the root object", R"({ "gem_name": "r" } trailing)", GemNameKey },
            { "invalid json", R"({ "gem_name": )", GemNameKey },
            { "root is an array", R"([ "gem_name" ])", GemNameKey },
            { "escaped name", R"({ "gem_name": "a\"b)" "\xC3\xA9" R"(\\c" })", GemNameKey },
            { "import directive", R"({ "$import": "../gems/imported.json", "external_subdirectories": [ "../gems/b" ] })", GemNameKey },
            { "import overrides an earlier name", R"({ "gem_name": "local", "$import": "../gems/imported.json" })", GemNameKey },
            { "name after an import", R"({ "$import": "../gems/imported.json", "gem_name": "local" })", GemNameKey },
            { "escaped pointer key with a literal look-alike", R"({ "m~0n": "literal", "m~n": "tilde" })", "/m~0n" },
            { "import-prefix keys", R"({ "$": 1, "": 2, "gem_name": "r" })", GemNameKey },
            { "dollar key deep inside", R"({ "gem_name": "r", "x": [ { "y": { "$imp": "z" } } ] })", GemNameKey },
            { "nested pointer key", R"({ "a": { "b": "nested" } })", "/a/b" },
            { "escaped pointer key", R"({ "a/b": "slash", "m~n": "tilde" })", "/a~1b" },
            { "key without slash", R"({ "gem_name": "r" })", "gem_name" },
            { "empty key", R"({ "gem_name": "r" })", "" },
            { "utf-8 byte order mark", "\xEF\xBB\xBF{ \"gem_name\": \"bom\" }", GemNameKey },
        };
        int index = 0;
        for (const Case& c : cases)
        {
            const AZStd::string relative = AZStd::string::format("case%d/manifest.json", index++);
            const AZ::IO::FixedMaxPath path = Write(relative.c_str(), c.m_content);
            ExpectSameAsReference(path.Native(), c.m_key, c.m_name);
        }

        // Files that cannot be merged at all.
        const AZ::IO::FixedMaxPath empty = Write("empty/manifest.json", "");
        ExpectSameAsReference(empty.Native(), GemNameKey, "empty file");
        ExpectSameAsReference(m_folder.Resolve("does/not/exist.json").Native(), GemNameKey, "missing file");
        ExpectSameAsReference("", GemNameKey, "empty path");

        // A path that is not null-terminated where the view ends.
        const AZ::IO::FixedMaxPath nested = Write("unterminated/manifest.json", R"({ "gem_name": "u", "external_subdirectories": [ "../gems/b" ] })");
        const AZStd::string withSuffix = AZStd::string(nested.Native()) + "XYZ";
        ExpectSameAsReference(AZStd::string_view(withSuffix).substr(0, nested.Native().size()), GemNameKey, "unterminated path");
    }

    TEST_F(VisitManifestJsonFixture, MatchesReference_OnTheEngineManifests)
    {
        AZ::SettingsRegistryImpl registry;
        const AZ::IO::FixedMaxPath engineRoot = AZ::SettingsRegistryMergeUtils::FindEngineRoot(registry);
        const AZ::IO::FixedMaxPath engineJson = engineRoot / "engine.json";
        if (engineRoot.empty() || !AZ::IO::SystemFile::Exists(engineJson.c_str()))
        {
            GTEST_SKIP() << "engine.json not found from the test executable";
        }
        size_t callbacks = 0;
        ExpectSameAsReference(engineJson.Native(), AZ::SettingsRegistryMergeUtils::EngineNameKey, "engine.json", &callbacks);
        EXPECT_GT(callbacks, 1u) << "the engine manifest lists gems; the comparison must have visited them";
    }
} // namespace UnitTest
