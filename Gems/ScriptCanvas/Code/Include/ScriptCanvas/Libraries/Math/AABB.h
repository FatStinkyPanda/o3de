/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <ScriptCanvas/ScriptCanvasAPI.h>

#include <AzCore/Math/Aabb.h>
#include <AzCore/Math/Obb.h>
#include <AzCore/Math/Transform.h>
#include <AzCore/Math/Vector3.h>
#include <AzCore/std/tuple.h>


namespace ScriptCanvas
{
    namespace AABBFunctions
    {
        SCRIPTCANVAS_API AZ::Aabb AddAABB(AZ::Aabb a, const AZ::Aabb& b);

        SCRIPTCANVAS_API AZ::Aabb AddPoint(AZ::Aabb source, AZ::Vector3 point);

        SCRIPTCANVAS_API AZ::Aabb ApplyTransform(AZ::Aabb source, const AZ::Transform& transformType);

        SCRIPTCANVAS_API AZ::Vector3 Center(const AZ::Aabb& source);

        SCRIPTCANVAS_API AZ::Aabb Clamp(const AZ::Aabb& source, const AZ::Aabb& clamp);

        SCRIPTCANVAS_API bool ContainsAABB(const AZ::Aabb& source, const AZ::Aabb& candidate);

        SCRIPTCANVAS_API bool ContainsVector3(const AZ::Aabb& source, const AZ::Vector3& candidate);

        SCRIPTCANVAS_API double Distance(const AZ::Aabb& source, const AZ::Vector3 point);

        SCRIPTCANVAS_API AZ::Aabb Expand(const AZ::Aabb& source, const AZ::Vector3 delta);

        SCRIPTCANVAS_API AZ::Vector3 Extents(const AZ::Aabb& source);

        SCRIPTCANVAS_API AZ::Aabb FromCenterHalfExtents(const AZ::Vector3 center, const AZ::Vector3 halfExtents);

        SCRIPTCANVAS_API AZ::Aabb FromCenterRadius(const AZ::Vector3 center, const double radius);

        SCRIPTCANVAS_API AZ::Aabb FromMinMax(const AZ::Vector3 min, const AZ::Vector3 max);

        SCRIPTCANVAS_API AZ::Aabb FromOBB(const AZ::Obb& source);

        SCRIPTCANVAS_API AZ::Aabb FromPoint(const AZ::Vector3& source);

        SCRIPTCANVAS_API AZ::Vector3 GetMax(const AZ::Aabb& source);

        SCRIPTCANVAS_API AZ::Vector3 GetMin(const AZ::Aabb& source);

        SCRIPTCANVAS_API bool IsFinite(const AZ::Aabb& source);

        SCRIPTCANVAS_API bool IsValid(const AZ::Aabb& source);

        SCRIPTCANVAS_API AZ::Aabb Null();

        SCRIPTCANVAS_API bool Overlaps(const AZ::Aabb& a, const AZ::Aabb& b);

        SCRIPTCANVAS_API double SurfaceArea(const AZ::Aabb& source);

        SCRIPTCANVAS_API AZStd::tuple<AZ::Vector3, double> ToSphere(const AZ::Aabb& source);

        SCRIPTCANVAS_API AZ::Aabb Translate(const AZ::Aabb& source, const AZ::Vector3 translation);

        SCRIPTCANVAS_API double XExtent(const AZ::Aabb& source);

        SCRIPTCANVAS_API double YExtent(const AZ::Aabb& source);

        SCRIPTCANVAS_API double ZExtent(const AZ::Aabb& source);
    } // namespace AABBFunctions
} // namespace ScriptCanvas


#include <Include/ScriptCanvas/Libraries/Math/AABB.generated.h>