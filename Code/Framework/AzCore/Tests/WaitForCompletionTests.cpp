/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/std/parallel/atomic.h>
#include <AzCore/std/parallel/binary_semaphore.h>
#include <AzCore/std/parallel/thread.h>
#include <Tests/WaitForCompletion.h>
#include <gtest/gtest-spi.h>

namespace UnitTest
{
    TEST(WaitForCompletion, TimelySignal_NoFailure)
    {
        AZStd::binary_semaphore signal;
        signal.release();
        ::testing::TestPartResultArray failures;
        {
            ::testing::ScopedFakeTestPartResultReporter reporter(
                ::testing::ScopedFakeTestPartResultReporter::INTERCEPT_ONLY_CURRENT_THREAD, &failures);
            WaitForCompletion(signal, AZStd::chrono::seconds(1));
        }
        EXPECT_EQ(0, failures.size());
    }

    // A late signal is reported as one failure, and the wait does not return before the signal: the work that uses the
    // test's locals has finished when it returns.
    TEST(WaitForCompletion, LateSignal_ReportsOneFailureAndStillWaitsForTheSignal)
    {
        AZStd::binary_semaphore signal;
        AZStd::atomic_bool workDone{ false };
        AZStd::thread worker(
            [&signal, &workDone]()
            {
                AZStd::this_thread::sleep_for(AZStd::chrono::milliseconds(1500));
                workDone = true;
                signal.release();
            });
        ::testing::TestPartResultArray failures;
        {
            ::testing::ScopedFakeTestPartResultReporter reporter(
                ::testing::ScopedFakeTestPartResultReporter::INTERCEPT_ONLY_CURRENT_THREAD, &failures);
            WaitForCompletion(signal, AZStd::chrono::seconds(1));
        }
        EXPECT_TRUE(workDone);
        ASSERT_EQ(1, failures.size());
        EXPECT_TRUE(failures.GetTestPartResult(0).nonfatally_failed());
        worker.join();
    }
} // namespace UnitTest
