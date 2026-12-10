/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzCore/std/chrono/chrono.h>
#include <AzCore/UnitTest/TestTypes.h>

namespace UnitTest
{
    //! Waits for a signal released by work running on another thread (a completion callback, a worker thread).
    //! That work typically uses objects that are locals of the calling test (the signal itself, counters, buffers,
    //! mocks), so the test must not leave before the signal arrives. A signal that takes longer than the time limit
    //! is reported as a test failure, and then still waited for: leaving early would let the late work touch
    //! destroyed objects. A real hang therefore ends in the test runner's own timeout.
    template<class Semaphore>
    void WaitForCompletion(Semaphore& signal, AZStd::chrono::seconds timeLimit = AZStd::chrono::seconds(5))
    {
        if (!signal.try_acquire_for(timeLimit))
        {
            ADD_FAILURE() << "the work did not complete within " << timeLimit.count() << " seconds";
            signal.acquire();
        }
    }
} // namespace UnitTest
