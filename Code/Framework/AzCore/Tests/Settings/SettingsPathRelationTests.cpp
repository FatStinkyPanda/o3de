/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/IO/Path/Path.h>
#include <AzCore/Settings/SettingsRegistryMergeUtils.h>
#include <AzCore/UnitTest/TestTypes.h>
#include <AzCore/std/containers/vector.h>
#include <AzCore/std/string/string.h>

namespace UnitTest
{
    namespace
    {
        // AZ::SettingsRegistryMergeUtils::IsPathAncestorDescendantOrEqual before its fast path for plain JSON pointer keys,
        // kept verbatim as the reference.
        bool ReferenceIsPathAncestorDescendantOrEqual(AZStd::string_view candidatePath, AZStd::string_view inputPath)
        {
            const AZ::IO::PathView candidateView{ candidatePath, AZ::IO::PosixPathSeparator };
            const AZ::IO::PathView inputView{ inputPath, AZ::IO::PosixPathSeparator };
            return inputView.empty() || candidateView.IsRelativeTo(inputView) || inputView.IsRelativeTo(candidateView);
        }

        AZStd::vector<AZStd::string> AllStrings(const char* alphabet, size_t maxLength)
        {
            AZStd::vector<AZStd::string> result{ AZStd::string{} };
            AZStd::vector<AZStd::string> previous{ AZStd::string{} };
            for (size_t length = 1; length <= maxLength; ++length)
            {
                AZStd::vector<AZStd::string> next;
                for (const AZStd::string& prefix : previous)
                {
                    for (const char* c = alphabet; *c; ++c)
                    {
                        next.push_back(prefix + *c);
                    }
                }
                result.insert(result.end(), next.begin(), next.end());
                previous = AZStd::move(next);
            }
            return result;
        }
    }

    using SettingsPathRelationTests = LeakDetectionFixture;

    TEST_F(SettingsPathRelationTests, KnownAnswers)
    {
        using AZ::SettingsRegistryMergeUtils::IsPathAncestorDescendantOrEqual;
        // the examples documented in SettingsRegistryMergeUtils.h
        EXPECT_TRUE(IsPathAncestorDescendantOrEqual("/Amazon/AzCore/Bootstrap", "/Amazon/AzCore"));
        EXPECT_TRUE(IsPathAncestorDescendantOrEqual("/Amazon/AzCore/Bootstrap", "/Amazon/AzCore/Bootstrap"));
        EXPECT_TRUE(IsPathAncestorDescendantOrEqual("/Amazon/AzCore/Bootstrap", "/Amazon/AzCore/Bootstrap/project_path"));
        EXPECT_FALSE(IsPathAncestorDescendantOrEqual("/Amazon/AzCore/Bootstrap", "/Amazon/Project/Settings/project_name"));
        EXPECT_TRUE(IsPathAncestorDescendantOrEqual("/Amazon/AzCore/Bootstrap", ""));
        // a shared prefix that is not a whole path element
        EXPECT_FALSE(IsPathAncestorDescendantOrEqual("/Amazon/AzCore/Bootstrap", "/Amazon/AzCore/Boot"));
        EXPECT_FALSE(IsPathAncestorDescendantOrEqual("/Amazon/AzCore/Boot", "/Amazon/AzCore/Bootstrap/project_path"));
    }

    TEST_F(SettingsPathRelationTests, MatchesReference_AllShortPathPairs)
    {
        // Every pair of strings of up to 4 characters over '/', 'a', 'b' and '.': covers empty paths, roots, repeated and
        // trailing separators, '.' and '..' elements, and shared prefixes inside an element.
        const AZStd::vector<AZStd::string> strings = AllStrings("/ab.", 4);
        ASSERT_EQ(strings.size(), size_t(1 + 4 + 16 + 64 + 256));
        for (const AZStd::string& candidate : strings)
        {
            for (const AZStd::string& input : strings)
            {
                ASSERT_EQ(AZ::SettingsRegistryMergeUtils::IsPathAncestorDescendantOrEqual(candidate, input),
                    ReferenceIsPathAncestorDescendantOrEqual(candidate, input))
                    << "candidate '" << candidate.c_str() << "', input '" << input.c_str() << "'";
            }
        }
    }

    TEST_F(SettingsPathRelationTests, MatchesReference_AllShortPathPairsWithBackslashAndColon)
    {
        // Every pair of strings of up to 3 characters that also use '\\' (a separator to PathView even in POSIX mode) and ':'.
        const AZStd::vector<AZStd::string> strings = AllStrings("/ab.\\:", 3);
        ASSERT_EQ(strings.size(), size_t(1 + 6 + 36 + 216));
        for (const AZStd::string& candidate : strings)
        {
            for (const AZStd::string& input : strings)
            {
                ASSERT_EQ(AZ::SettingsRegistryMergeUtils::IsPathAncestorDescendantOrEqual(candidate, input),
                    ReferenceIsPathAncestorDescendantOrEqual(candidate, input))
                    << "candidate '" << candidate.c_str() << "', input '" << input.c_str() << "'";
            }
        }
    }

    TEST_F(SettingsPathRelationTests, MatchesReference_TokenPathPairs)
    {
        const char* tokens[] = { "/", "/Amazon", "/AzCore", "/Bootstrap", "/project_path", "/Boot", "strap", "//", "/.", "/..",
                                 "\\", ":", "/a", "a", "/~1", "/0" };
        const AZ::u64 tokenCount = AZ_ARRAY_SIZE(tokens);
        AZ::u64 state = 0x9A7Bull;
        auto next = [&state]()
        {
            AZ::u64 z = (state += 0x9E3779B97F4A7C15ull);
            z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
            z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
            return z ^ (z >> 31);
        };
        auto randomPath = [&]()
        {
            AZStd::string path;
            const AZ::u64 length = next() % 6;
            for (AZ::u64 i = 0; i < length; ++i)
            {
                path += tokens[next() % tokenCount];
            }
            return path;
        };
        for (int sample = 0; sample < 20000; ++sample)
        {
            AZStd::string candidate = randomPath();
            AZStd::string input = (next() % 4 == 0) ? candidate + randomPath() : randomPath(); // also descendants
            if (next() % 2)
            {
                AZStd::swap(candidate, input);
            }
            ASSERT_EQ(AZ::SettingsRegistryMergeUtils::IsPathAncestorDescendantOrEqual(candidate, input),
                ReferenceIsPathAncestorDescendantOrEqual(candidate, input))
                << "candidate '" << candidate.c_str() << "', input '" << input.c_str() << "'";
        }
    }
} // namespace UnitTest
