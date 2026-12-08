/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <ScriptCanvas/ScriptCanvasAPI.h>

#include <AzCore/Component/EntityId.h>
#include <AzCore/Math/Vector3.h>

namespace ScriptCanvas
{
    namespace EntityFunctions
    {
        SCRIPTCANVAS_API AZ::Vector3 GetEntityRight(AZ::EntityId entityId, double scale);

        SCRIPTCANVAS_API AZ::Vector3 GetEntityForward(AZ::EntityId entityId, double scale);

        SCRIPTCANVAS_API AZ::Vector3 GetEntityUp(AZ::EntityId entityId, double scale);

        SCRIPTCANVAS_API void Rotate(const AZ::EntityId& entityId, const AZ::Vector3& angles);

        SCRIPTCANVAS_API bool IsActive(const AZ::EntityId& entityId);

        SCRIPTCANVAS_API bool IsValid(const AZ::EntityId& source);

        SCRIPTCANVAS_API AZStd::string ToString(const AZ::EntityId& source);
    } // namespace EntityFunctions
} // namespace ScriptCanvas

#include <Include/ScriptCanvas/Libraries/Entity/EntityFunctions.generated.h>
