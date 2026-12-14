/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <EMotionFX/Source/Allocators.h>
#include <EMotionFX/Source/EMotionFXConfig.h>
#include <EMotionFX/Source/MotionData/MotionData.h>
#include <EMotionFX/Source/Transform.h>

#include <MCore/Source/CompressedQuaternion.h>

#include <AzCore/Math/Quaternion.h>
#include <AzCore/Math/Vector3.h>
#include <AzCore/Memory/Memory.h>
#include <AzCore/RTTI/RTTI.h>
#include <AzCore/std/containers/vector.h>

namespace EMotionFX
{
    class Pose;
    class MotionInstance;
    class RootMotionExtractData;

    class NonUniformMotionData
        : public MotionData
    {
    public:
        AZ_CLASS_ALLOCATOR(NonUniformMotionData, MotionAllocator)
        AZ_RTTI(NonUniformMotionData, "{AD5CF6AD-A805-4F4C-BDBD-517538A9CB14}", MotionData)

        template <class T>
        struct KeyTrack
        {
            AZStd::vector<float> m_times;
            AZStd::vector<T> m_values;
        };
        using FloatTrack = KeyTrack<float>;
        using Vector3Track = KeyTrack<AZ::Vector3>;
        using QuaternionTrack = KeyTrack<MCore::Compressed16BitQuaternion>;

        NonUniformMotionData() = default;
        EMFX_API ~NonUniformMotionData() override;

        EMFX_API void InitFromNonUniformData(const NonUniformMotionData* motionData, bool keepSameSampleRate=true, float newSampleRate=30.0f, bool updateDuration=false) override;
        EMFX_API void RemoveRedundantKeyframes(bool updateDurationAfterwards=false);
        EMFX_API void Optimize(const OptimizeSettings& settings) override;
        EMFX_API bool Read(MCore::Stream* stream, const ReadSettings& readSettings) override;
        EMFX_API bool Save(MCore::Stream* stream, const SaveSettings& saveSettings) const override;
        EMFX_API size_t CalcStreamSaveSizeInBytes(const SaveSettings& saveSettings) const override;
        EMFX_API AZ::u32 GetStreamSaveVersion() const override;
        EMFX_API const char* GetSceneSettingsName() const override;

        EMFX_API Transform SampleJointTransform(const MotionDataSampleSettings& settings, size_t jointSkeletonIndex) const override;
        EMFX_API void SamplePose(const MotionDataSampleSettings& settings, Pose* outputPose) const override;

        EMFX_API Transform SampleJointTransform(float sampleTime, size_t jointDataIndex) const override;
        EMFX_API AZ::Vector3 SampleJointPosition(float sampleTime, size_t jointDataIndex) const override;
        EMFX_API AZ::Quaternion SampleJointRotation(float sampleTime, size_t jointDataIndex) const override;
        EMFX_API float SampleMorph(float sampleTime, size_t morphDataIndex) const override;
        EMFX_API float SampleFloat(float sampleTime, size_t floatDataIndex) const override;

        EMFX_API void AllocateJointPositionSamples(size_t jointDataIndex, size_t numSamples);
        EMFX_API void AllocateJointRotationSamples(size_t jointDataIndex, size_t numSamples);
        EMFX_API void AllocateMorphSamples(size_t morphDataIndex, size_t numSamples);
        EMFX_API void AllocateFloatSamples(size_t floatDataIndex, size_t numSamples);

        EMFX_API void ClearAllJointTransformSamples() override;
        EMFX_API void ClearAllMorphSamples() override;
        EMFX_API void ClearAllFloatSamples() override;
        EMFX_API void ClearJointPositionSamples(size_t jointDataIndex) override;
        EMFX_API void ClearJointRotationSamples(size_t jointDataIndex) override;
        EMFX_API void ClearJointTransformSamples(size_t jointDataIndex) override;
        EMFX_API void ClearMorphSamples(size_t morphDataIndex) override;
        EMFX_API void ClearFloatSamples(size_t floatDataIndex) override;

        EMFX_API bool VerifyIntegrity() const override;

        //! Animation tracks in the DCC tool formats are often stored individually, each having its own duration.
        //! For the motion data, it is required to have tracks with the same duration and e.g. a position track
        //! has to match the duration of a morph track. This will be automatically fixed by adding missing
        //! keyframes at the end of the tracks to match the animation's global duration. The value of these
        //! are the same as the last one of the given track so that they freeze at that value.
        EMFX_API void FixMissingEndKeyframes();

        EMFX_API void ScaleData(float scaleFactor) override;
        EMFX_API void UpdateDuration() override;

        EMFX_API Vector3Key GetJointPositionSample(size_t jointDataIndex, size_t sampleIndex) const;
        EMFX_API QuaternionKey GetJointRotationSample(size_t jointDataIndex, size_t sampleIndex) const;
        EMFX_API FloatKey GetMorphSample(size_t morphDataIndex, size_t sampleIndex) const;
        EMFX_API FloatKey GetFloatSample(size_t floatDataIndex, size_t sampleIndex) const;

        EMFX_API bool IsJointPositionAnimated(size_t jointDataIndex) const override;
        EMFX_API bool IsJointRotationAnimated(size_t jointDataIndex) const override;
        EMFX_API bool IsJointAnimated(size_t jointDataIndex) const override;
        EMFX_API bool IsMorphAnimated(size_t morphDataIndex) const override;
        EMFX_API bool IsFloatAnimated(size_t floatDataIndex) const override;

        EMFX_API size_t GetNumJointPositionSamples(size_t jointDataIndex) const;
        EMFX_API size_t GetNumJointRotationSamples(size_t jointDataIndex) const;
        EMFX_API size_t GetNumMorphSamples(size_t morphDataIndex) const;
        EMFX_API size_t GetNumFloatSamples(size_t floatDataIndex) const;

        const Vector3Track& GetJointPositionTrack(size_t jointDataIndex) const;
        const QuaternionTrack& GetJointRotationTrack(size_t jointDataIndex) const;
        const FloatTrack& GetMorphTrack(size_t morphDataIndex) const;
        const FloatTrack& GetFloatTrack(size_t floatDataIndex) const;

        EMFX_API void SetJointPositionSample(size_t jointDataIndex, size_t sampleIndex, const Vector3Key& key);
        EMFX_API void SetJointRotationSample(size_t jointDataIndex, size_t sampleIndex, const QuaternionKey& key);
        EMFX_API void SetMorphSample(size_t morphDataIndex, size_t sampleIndex, const FloatKey& key);
        EMFX_API void SetFloatSample(size_t floatDataIndex, size_t sampleIndex, const FloatKey& key);
        void SetJointPositionSamples(size_t jointDataIndex, const Vector3Track& track);
        void SetJointRotationSamples(size_t jointDataIndex, const QuaternionTrack& track);

#ifndef EMFX_SCALE_DISABLED
        EMFX_API void AllocateJointScaleSamples(size_t jointDataIndex, size_t numSamples);
        EMFX_API void ClearJointScaleSamples(size_t jointDataIndex) override;
        EMFX_API Vector3Key GetJointScaleSample(size_t jointDataIndex, size_t sampleIndex) const;
        EMFX_API bool IsJointScaleAnimated(size_t jointDataIndex) const override;
        EMFX_API size_t GetNumJointScaleSamples(size_t jointDataIndex) const;
        const Vector3Track& GetJointScaleTrack(size_t jointDataIndex) const;
        EMFX_API void SetJointScaleSample(size_t jointDataIndex, size_t sampleIndex, const Vector3Key& key);
        void SetJointScaleSamples(size_t jointDataIndex, const Vector3Track& track);
        EMFX_API AZ::Vector3 SampleJointScale(float sampleTime, size_t jointDataIndex) const override;
#endif
        EMFX_API void ExtractRootMotion(size_t sampleJointDataIndex, size_t rootJointDataIndex, const RootMotionExtractionData& data) override;
        void SmoothData(const RootMotionExtractionData& data);

        NonUniformMotionData& operator=(const NonUniformMotionData& sourceMotionData);

    private:
        struct JointData
        {
            Vector3Track m_positionTrack;
            QuaternionTrack m_rotationTrack;
#ifndef EMFX_SCALE_DISABLED
            Vector3Track m_scaleTrack;
#endif
        };

        struct FloatData
        {
            FloatTrack m_track;
        };

        EMFX_API MotionData* CreateNew() const override;
        static bool VerifyKeyTrackTimeIntegrity(const AZStd::vector<float>& timeValues);
        bool VerifyStartEndTimeIntegrity(const AZStd::vector<float>& timeValues, bool& firstCheck, float& startTime, float& endTime) const;
        EMFX_API void ResizeSampleData(size_t numJoints, size_t numMorphs, size_t numFloats) override;
        EMFX_API void ClearAllData() override;
        EMFX_API void AddJointSampleData(size_t jointDataIndex) override;
        EMFX_API void AddMorphSampleData(size_t morphDataIndex) override;
        EMFX_API void AddFloatSampleData(size_t floatDataIndex) override;
        EMFX_API void RemoveJointSampleData(size_t jointDataIndex) override;
        EMFX_API void RemoveMorphSampleData(size_t morphDataIndex) override;
        EMFX_API void RemoveFloatSampleData(size_t floatDataIndex) override;

        template<class KeyTrackType>
        void FixMissingEndKeyframes(KeyTrackType& keytrack, float endTimeToMatch);

    private:
        AZStd::vector<JointData> m_jointData;
        AZStd::vector<FloatData> m_morphData;
        AZStd::vector<FloatData> m_floatData;
    };
} // namespace EMotionFX
