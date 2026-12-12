/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzCore/Math/MathUtils.h>
#include <AzCore/std/containers/vector.h>
#include <AzCore/std/parallel/atomic.h>
#include <AzCore/std/parallel/thread.h>

namespace ImageProcessingAtom
{
    //! Calls processChunk(begin, end) for each consecutive range [begin, end) of [0, count), every range chunkSize long
    //! except perhaps the last. The ranges are handed out one at a time to up to numThreads threads (one of them the calling
    //! thread, and never more threads than ranges), and the call returns when all ranges are done. Callers use it where every
    //! range's result is independent of the others, so the result does not depend on the number of threads.
    template<class ProcessChunk>
    void ForEachChunkOnThreads(AZ::u32 count, AZ::u32 chunkSize, AZ::u32 numThreads, const ProcessChunk& processChunk)
    {
        AZ_Assert(chunkSize > 0, "ForEachChunkOnThreads needs a chunk size above 0");
        const AZ::u32 chunkCount = count / chunkSize + (count % chunkSize != 0 ? 1 : 0);
        if (chunkCount == 0)
        {
            return;
        }

        AZStd::atomic<AZ::u32> nextChunk{ 0 };
        auto processChunks = [&]()
        {
            for (AZ::u32 chunk = nextChunk.fetch_add(1); chunk < chunkCount; chunk = nextChunk.fetch_add(1))
            {
                const AZ::u32 begin = chunk * chunkSize;
                processChunk(begin, AZ::GetMin(begin + chunkSize, count));
            }
        };

        const AZ::u32 threadCount = AZ::GetClamp(numThreads, 1u, chunkCount);
        AZStd::vector<AZStd::thread> workers;
        workers.reserve(threadCount - 1);
        for (AZ::u32 threadIdx = 1; threadIdx < threadCount; ++threadIdx)
        {
            workers.emplace_back(processChunks);
        }
        processChunks();
        for (AZStd::thread& worker : workers)
        {
            worker.join();
        }
    }
} // namespace ImageProcessingAtom
