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

#include <AzCore/Math/Quaternion.h>
#include <AzCore/Math/Vector3.h>
#include <AzCore/Memory/Memory.h>
#include <AzCore/RTTI/RTTI.h>
#include <AzCore/std/containers/vector.h>

#include <MCore/Source/CompressedQuaternion.h>

namespace EMotionFX
{
    class Pose;

    class UniformMotionData
        : public MotionData
    {
    public:
        AZ_CLASS_ALLOCATOR(UniformMotionData, MotionAllocator)
        AZ_RTTI(UniformMotionData, "{822B1269-FF6F-4406-A3A5-E1E39C289941}", MotionData)

        struct InitSettings
        {
            size_t m_numJoints = 0;
            size_t m_numMorphs = 0;
            size_t m_numFloats = 0;
            size_t m_numSamples = 0;
            float m_sampleRate = 30.0f;
        };

        UniformMotionData() = default;
        EMFX_API ~UniformMotionData() override;

        EMFX_API void InitFromNonUniformData(const NonUniformMotionData* motionData, bool keepSameSampleRate=true, float newSampleRate=30.0f, bool updateDuration=false) override;
        EMFX_API bool Read(MCore::Stream* stream, const ReadSettings& readSettings) override;
        EMFX_API bool Save(MCore::Stream* stream, const SaveSettings& saveSettings) const override;
        EMFX_API size_t CalcStreamSaveSizeInBytes(const SaveSettings& saveSettings) const override;
        EMFX_API AZ::u32 GetStreamSaveVersion() const override;
        bool GetSupportsOptimizeSettings() const override { return false; }
        EMFX_API const char* GetSceneSettingsName() const override;

        // Overloaded.
        EMFX_API Transform SampleJointTransform(const MotionDataSampleSettings& settings, size_t jointSkeletonIndex) const override;
        EMFX_API void SamplePose(const MotionDataSampleSettings& settings, Pose* outputPose) const override;
        EMFX_API float SampleMorph(float sampleTime, size_t morphDataIndex) const override;
        EMFX_API float SampleFloat(float sampleTime, size_t floatDataIndex) const override;
        EMFX_API Transform SampleJointTransform(float sampleTime, size_t jointDataIndex) const override;
        EMFX_API AZ::Vector3 SampleJointPosition(float sampleTime, size_t jointDataIndex) const override;
        EMFX_API AZ::Quaternion SampleJointRotation(float sampleTime, size_t jointDataIndex) const override;

        // Initialize, allocate and clear.
        EMFX_API void Init(const InitSettings& settings);
        EMFX_API void AllocateJointPositionSamples(size_t jointDataIndex);
        EMFX_API void AllocateJointRotationSamples(size_t jointDataIndex);
        EMFX_API void AllocateMorphSamples(size_t morphDataIndex);
        EMFX_API void AllocateFloatSamples(size_t floatDataIndex);

        EMFX_API void ClearAllJointTransformSamples() override;
        EMFX_API void ClearAllMorphSamples() override;
        EMFX_API void ClearAllFloatSamples() override;
        EMFX_API void ClearJointPositionSamples(size_t jointDataIndex) override;
        EMFX_API void ClearJointRotationSamples(size_t jointDataIndex) override;
        EMFX_API void ClearJointTransformSamples(size_t jointDataIndex) override;
        EMFX_API void ClearMorphSamples(size_t morphDataIndex) override;
        EMFX_API void ClearFloatSamples(size_t floatDataIndex) override;

        // Get data.
        EMFX_API Vector3Key GetJointPositionSample(size_t jointDataIndex, size_t sampleIndex) const;
        EMFX_API QuaternionKey GetJointRotationSample(size_t jointDataIndex, size_t sampleIndex) const;
        EMFX_API FloatKey GetMorphSample(size_t morphDataIndex, size_t sampleIndex) const;
        EMFX_API FloatKey GetFloatSample(size_t floatDataIndex, size_t sampleIndex) const;

        EMFX_API bool IsJointPositionAnimated(size_t jointDataIndex) const override;
        EMFX_API bool IsJointRotationAnimated(size_t jointDataIndex) const override;
        EMFX_API bool IsJointAnimated(size_t jointDataIndex) const override;
        EMFX_API bool IsMorphAnimated(size_t morphDataIndex) const override;
        EMFX_API bool IsFloatAnimated(size_t floatDataIndex) const override;

        EMFX_API void SetJointPositionSample(size_t jointDataIndex, size_t sampleIndex, const AZ::Vector3& position);
        EMFX_API void SetJointRotationSample(size_t jointDataIndex, size_t sampleIndex, const AZ::Quaternion& rotation);
        EMFX_API void SetMorphSample(size_t morphDataIndex, size_t sampleIndex, float value);
        EMFX_API void SetFloatSample(size_t floatDataIndex, size_t sampleIndex, float value);
        void SetJointPositionSamples(size_t jointDataIndex, const AZStd::vector<AZ::Vector3>& positions);
        void SetJointRotationSamples(size_t jointDataIndex, const AZStd::vector<AZ::Quaternion>& rotations);

#ifndef EMFX_SCALE_DISABLED
        EMFX_API void AllocateJointScaleSamples(size_t jointDataIndex);
        EMFX_API void ClearJointScaleSamples(size_t jointDataIndex) override;
        EMFX_API Vector3Key GetJointScaleSample(size_t jointDataIndex, size_t sampleIndex) const;
        EMFX_API bool IsJointScaleAnimated(size_t jointDataIndex) const override;
        EMFX_API void SetJointScaleSample(size_t jointDataIndex, size_t sampleIndex, const AZ::Vector3& scale);
        void SetJointScaleSamples(size_t jointDataIndex, const AZStd::vector<AZ::Vector3>& scales);
        EMFX_API AZ::Vector3 SampleJointScale(float sampleTime, size_t jointDataIndex) const override;
#endif

        EMFX_API size_t GetNumSamples() const;
        EMFX_API float GetSampleSpacing() const;
        EMFX_API void SetSampleRate(float sampleRate) override;
        EMFX_API void UpdateDuration() override;

    private:
        struct JointData
        {
            AZStd::vector<AZ::Vector3> m_positions;
            AZStd::vector<MCore::Compressed16BitQuaternion> m_rotations;
#ifndef EMFX_SCALE_DISABLED
            AZStd::vector<AZ::Vector3> m_scales;
#endif
        };

        struct FloatData
        {
            AZStd::vector<float> m_values;
        };

        EMFX_API MotionData* CreateNew() const override;
        EMFX_API void ResizeSampleData(size_t numJoints, size_t numMorphs, size_t numFloats) override;
        EMFX_API void ClearAllData() override;
        EMFX_API void AddJointSampleData(size_t jointDataIndex) override;
        EMFX_API void AddMorphSampleData(size_t morphDataIndex) override;
        EMFX_API void AddFloatSampleData(size_t floatDataIndex) override;
        EMFX_API void RemoveJointSampleData(size_t jointDataIndex) override;
        EMFX_API void RemoveMorphSampleData(size_t morphDataIndex) override;
        EMFX_API void RemoveFloatSampleData(size_t floatDataIndex) override;

    private:
        EMFX_API void ScaleData(float scaleFactor) override;
        void UpdateSampleSpacing();

        AZStd::vector<JointData> m_jointData;
        AZStd::vector<FloatData> m_morphData;
        AZStd::vector<FloatData> m_floatData;
        size_t m_numSamples = 0;
        float m_sampleSpacing = 1.0f / 30.0f;
    };
} // namespace EMotionFX
