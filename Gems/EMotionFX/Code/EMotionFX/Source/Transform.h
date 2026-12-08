/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include "EMotionFXConfig.h"
#include <MCore/Source/MemoryCategoriesCore.h>
#include <AzCore/Math/Quaternion.h>
#include <AzCore/Math/Transform.h>


namespace EMotionFX
{
    // forward declarations
    enum EMotionExtractionFlags : uint8;


    class alignas(16) Transform
    {
        MCORE_MEMORYOBJECTCATEGORY(Transform, MCore::MCORE_SIMD_ALIGNMENT, EMFX_MEMCATEGORY_TRANSFORM);

    public:
        AZ_INLINE Transform() = default;
        EMFX_API Transform(const AZ::Vector3& pos, const AZ::Quaternion& rotation);
        EMFX_API Transform(const AZ::Vector3& pos, const AZ::Quaternion& rotation, const AZ::Vector3& scale);
        EMFX_API Transform(const AZ::Transform& transform);

        EMFX_API void Set(const AZ::Vector3& pos, const AZ::Quaternion& rotation);
        EMFX_API void Set(const AZ::Vector3& pos, const AZ::Quaternion& rotation, const AZ::Vector3& scale);

        EMFX_API void InitFromAZTransform(const AZ::Transform& transform);  // relatively slow as it decomposes the matrix
        EMFX_API AZ::Transform ToAZTransform() const;

        EMFX_API static Transform CreateIdentity();
        EMFX_API static Transform CreateIdentityWithZeroScale();
        EMFX_API static Transform CreateZero();

        EMFX_API void Identity();
        EMFX_API void IdentityWithZeroScale();
        EMFX_API void Zero();

        /**
         * Multiply this transform with another transform.
         * @param other The other transformation (right hand side in the multiplication).
         * @return Returns a reference to itself.
         */
        EMFX_API Transform& Multiply(const Transform& other);
        EMFX_API Transform Multiplied(const Transform& other) const;
        EMFX_API Transform& PreMultiply(const Transform& other);
        EMFX_API Transform PreMultiplied(const Transform& other) const;

        /**
         * Multiply this transform with another transform and store the result it in yet another.
         * @param other The other transformation (right hand side in the multiplication).
         * @param outResult The transform that will contain the result of the multiply.
         */
        EMFX_API void Multiply(const Transform& other, Transform* outResult) const;
        EMFX_API void PreMultiply(const Transform& other, Transform* outResult) const;

        // Transform points and vectors.
        EMFX_API AZ::Vector3 TransformPoint(const AZ::Vector3& point) const;     // Translate, rotate and scale a point.
        EMFX_API AZ::Vector3 TransformVector(const AZ::Vector3& v) const;        // Rotate and scale only.
        EMFX_API AZ::Vector3 RotateVector(const AZ::Vector3& v) const;           // Rotate only.

        /**
         * Inverse the transformation.
         * @return Returns a reference to itself.
         */
        EMFX_API Transform& Inverse();
        EMFX_API Transform Inversed() const;
        EMFX_API void CalcRelativeTo(const Transform& relativeTo, Transform* outTransform) const;
        EMFX_API Transform CalcRelativeTo(const Transform& relativeTo) const;

        /**
         * Inverse the transformation and output the inversed result into a given other transform.
         * @param outResult The transform that will receive the inversed transform.
         */
        EMFX_API void Inverse(Transform* outResult) const;

        /**
         * Mirror this transformation along a plane normal.
         * @param planeNormal The plane normal.
         * @return Returns a reference to itself.
         */
        EMFX_API Transform& Mirror(const AZ::Vector3& planeNormal);
        Transform& MirrorWithFlags(const AZ::Vector3& planeNormal, uint8 flags);

        EMFX_API Transform Mirrored(const AZ::Vector3& planeNormal) const;

        /**
         * Mirror this transformation along a plane normal.
         * @param planeNormal The plane normal.
         * @param outResult The transform to output the mirrored version into.
         */
        EMFX_API void Mirror(const AZ::Vector3& planeNormal, Transform* outResult) const;

        EMFX_API void ApplyDelta(const Transform& sourceTransform, const Transform& targetTransform);
        EMFX_API void ApplyDeltaMirrored(const Transform& sourceTransform, const Transform& targetTransform, const AZ::Vector3& mirrorPlaneNormal, uint8 mirrorFlags = 0);
        EMFX_API void ApplyDeltaWithWeight(const Transform& sourceTransform, const Transform& targetTransform, float weight);

        /**
         * Check if this transform has a non-identity scale or not.
         * @result Returns true when this transform has scaling included, otherwise false is returned.
         */
        EMFX_API bool CheckIfHasScale() const;

        void Log(const char* name = nullptr) const;
        EMFX_API Transform& Normalize();
        EMFX_API Transform Normalized() const;

        EMFX_API Transform& Blend(const Transform& dest, float weight);
        EMFX_API Transform& BlendAdditive(const Transform& dest, const Transform& orgTransform, float weight);
        EMFX_API Transform& ApplyAdditive(const Transform& additive);
        EMFX_API Transform& ApplyAdditive(const Transform& additive, float weight);
        EMFX_API Transform& Add(const Transform& other, float weight);
        EMFX_API Transform& Add(const Transform& other);
        EMFX_API Transform& Subtract(const Transform& other);

        EMFX_API void ApplyMotionExtractionFlags(EMotionExtractionFlags flags);
        EMFX_API Transform ProjectedToGroundPlane() const;

        static void ApplyMirrorFlags(Transform* inOutTransform, uint8 mirrorFlags);

        // operators
        Transform   operator +  (const Transform& right) const;
        Transform   operator -  (const Transform& right) const;
        EMFX_API Transform   operator *  (const Transform& right) const;
        Transform&  operator += (const Transform& right);
        Transform&  operator -= (const Transform& right);
        Transform&  operator *= (const Transform& right);
        EMFX_API bool        operator == (const Transform& right) const;
        bool        operator != (const Transform& right) const;

    public:
        AZ::Quaternion   m_rotation;             /**< The rotation. */
        AZ::Vector3      m_position;             /**< The position. */
        #ifndef EMFX_SCALE_DISABLED
            AZ::Vector3  m_scale;                /**< The scale. */
        #endif
    };
}   // namespace EMotionFX
