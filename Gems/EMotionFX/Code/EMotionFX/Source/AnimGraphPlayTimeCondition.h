/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <EMotionFX/Source/EMotionFXConfig.h>
#include <EMotionFX/Source/AnimGraphTransitionCondition.h>


namespace EMotionFX
{
    // forward declarations
    class AnimGraphInstance;

    class AnimGraphPlayTimeCondition
        : public AnimGraphTransitionCondition
    {
    public:
        AZ_RTTI(AnimGraphPlayTimeCondition, "{5368D058-9552-4282-A273-AA9344E65D2E}", AnimGraphTransitionCondition)
        AZ_CLASS_ALLOCATOR_DECL_API(EMFX_API)

        enum Mode : AZ::u8
        {
            MODE_REACHEDTIME    = 0,
            MODE_REACHEDEND     = 1,
            MODE_HASLESSTHAN    = 2
        };

        EMFX_API AnimGraphPlayTimeCondition();
        EMFX_API AnimGraphPlayTimeCondition(AnimGraph* animGraph);
        EMFX_API ~AnimGraphPlayTimeCondition();

        void Reinit() override;
        bool InitAfterLoading(AnimGraph* animGraph) override;

        void GetSummary(AZStd::string* outResult) const override;
        void GetTooltip(AZStd::string* outResult) const override;
        const char* GetPaletteName() const override;

        bool TestCondition(AnimGraphInstance* animGraphInstance) const override;

        EMFX_API void SetNodeId(AnimGraphNodeId nodeId);
        AnimGraphNodeId GetNodeId() const;
        AnimGraphNode* GetNode() const;
        void OnRemoveNode(AnimGraph* animGraph, AnimGraphNode* nodeToRemove) override;

        EMFX_API void SetPlayTime(float playTime);
        float GetPlayTime() const;

        EMFX_API void SetMode(Mode mode);
        Mode GetMode() const;
        const char* GetModeString() const;

        void GetAttributeStringForAffectedNodeIds(const AZStd::unordered_map<AZ::u64, AZ::u64>& convertedIds, AZStd::string& attributesString) const override;

        static void Reflect(AZ::ReflectContext* context);

    private:
        AZ::Crc32 GetModeVisibility() const;
        AZ::Crc32 GetPlayTimeVisibility() const;

        static const char* s_modeReachedPlayTimeX;
        static const char* s_modeReachedEnd;
        static const char* s_modeHasLessThanXSecondsLeft;

        AnimGraphNode*      m_node;
        AZ::u64             m_nodeId;
        float               m_playTime;
        Mode                m_mode;
    };
} // namespace EMotionFX
