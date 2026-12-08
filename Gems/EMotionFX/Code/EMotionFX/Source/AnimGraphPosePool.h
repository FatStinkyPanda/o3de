/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

// include required headers
#include "EMotionFXConfig.h"
#include <AzCore/std/containers/vector.h>



namespace EMotionFX
{
    // forward declarations
    class AnimGraphPose;
    class ActorInstance;


    /**
     *
     *
     *
     */
    class AnimGraphPosePool
    {
        MCORE_MEMORYOBJECTCATEGORY(AnimGraphPosePool, EMFX_DEFAULT_ALIGNMENT, EMFX_MEMCATEGORY_ANIMGRAPH_POSEPOOL);

    public:
        EMFX_API AnimGraphPosePool();
        EMFX_API ~AnimGraphPosePool();

        void Resize(size_t numPoses);

        EMFX_API AnimGraphPose* RequestPose(const ActorInstance* actorInstance);
        EMFX_API void FreePose(AnimGraphPose* pose);

        void FreeAllPoses();

        MCORE_INLINE size_t GetNumFreePoses() const             { return m_freePoses.size(); }
        MCORE_INLINE size_t GetNumPoses() const                 { return m_poses.size(); }
        MCORE_INLINE size_t GetNumUsedPoses() const             { return m_poses.size() - m_freePoses.size(); }
        MCORE_INLINE size_t GetNumMaxUsedPoses() const          { return m_maxUsed; }
        MCORE_INLINE void ResetMaxUsedPoses()                   { m_maxUsed = 0; }

    private:
        AZStd::vector<AnimGraphPose*>   m_poses;
        AZStd::vector<AnimGraphPose*>   m_freePoses;
        size_t                          m_maxUsed;
    };
}   // namespace EMotionFX
