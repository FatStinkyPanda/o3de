/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/UnitTest/TestTypes.h>
#include <AzCore/std/containers/small_vector.h>
#include <AzCore/std/string/string.h>

namespace UnitTest
{
    using SmallVectorTest = LeakDetectionFixture;

    namespace
    {
        // Reads every element through the const operator[] (the overload a const small_vector uses).
        template<class T, size_t N>
        AZStd::vector<T> ReadThroughConst(const AZStd::small_vector<T, N>& values)
        {
            AZStd::vector<T> out;
            for (size_t i = 0; i < values.size(); ++i)
            {
                out.push_back(values[i]);
            }
            return out;
        }
    }

    TEST_F(SmallVectorTest, Indexing_MutableAndConst_InlineAndHeap)
    {
        AZStd::small_vector<int, 4> values;
        const auto& constValues = values;
        for (int i = 0; i < 4; ++i)
        {
            values.emplace_back(i * 10);
        }
        // inline storage
        EXPECT_EQ(ReadThroughConst(values), (AZStd::vector<int>{ 0, 10, 20, 30 }));
        values[2] = 21;
        EXPECT_EQ(constValues[2], 21);

        // past the inline capacity: heap storage, contents kept
        values.push_back(40);
        values.emplace_back(50);
        EXPECT_EQ(values.size(), 6u);
        EXPECT_EQ(ReadThroughConst(values), (AZStd::vector<int>{ 0, 10, 21, 30, 40, 50 }));
        values[5] = 51;
        EXPECT_EQ(constValues[5], 51);
    }

    TEST_F(SmallVectorTest, ReserveResizeEraseClear_KeepValues)
    {
        AZStd::small_vector<AZStd::string, 2> values;
        values.emplace_back("a");
        values.reserve(8); // beyond the inline capacity: moves to the heap before growing
        values.emplace_back("b");
        values.emplace_back("c");
        EXPECT_EQ(ReadThroughConst(values), (AZStd::vector<AZStd::string>{ "a", "b", "c" }));

        values.erase(1);
        EXPECT_EQ(ReadThroughConst(values), (AZStd::vector<AZStd::string>{ "a", "c" }));

        values.resize(4, AZStd::string("z"));
        EXPECT_EQ(ReadThroughConst(values), (AZStd::vector<AZStd::string>{ "a", "c", "z", "z" }));

        const auto view = values.span();
        EXPECT_EQ(view.size(), 4u);
        EXPECT_EQ(view[1], "c");

        values.clear();
        EXPECT_TRUE(values.empty());
        values.emplace_back("again");
        EXPECT_EQ(ReadThroughConst(values), (AZStd::vector<AZStd::string>{ "again" }));
    }

    TEST_F(SmallVectorTest, CopyAndMove_KeepValues)
    {
        AZStd::small_vector<int, 3> inlineValues;
        inlineValues.emplace_back(1);
        inlineValues.emplace_back(2);
        AZStd::small_vector<int, 3> heapValues;
        for (int i = 0; i < 5; ++i)
        {
            heapValues.emplace_back(i);
        }

        const AZStd::small_vector<int, 3> inlineCopy(inlineValues);
        const AZStd::small_vector<int, 3> heapCopy(heapValues);
        EXPECT_EQ(ReadThroughConst(inlineCopy), (AZStd::vector<int>{ 1, 2 }));
        EXPECT_EQ(ReadThroughConst(heapCopy), (AZStd::vector<int>{ 0, 1, 2, 3, 4 }));

        AZStd::small_vector<int, 3> moved(AZStd::move(heapValues));
        EXPECT_EQ(ReadThroughConst(moved), (AZStd::vector<int>{ 0, 1, 2, 3, 4 }));
    }
} // namespace UnitTest
