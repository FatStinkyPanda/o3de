/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <AzCore/Debug/Trace.h>
#include <System/PhysXSystem.h>
#include <foundation/PxFoundation.h>

namespace PhysX
{
    //! The PhysX SDK is linked statically into each module that uses it, so its global foundation instance exists once
    //! per module. PxCreateFoundation sets it only in the module that created the foundation (the PhysX system's).
    //! Code in any other module that needs the foundation (PxGetFoundation, cooking, the SDK's error reporting) must
    //! first register the PhysX system's foundation in its own module with this function.
    //! Inline on purpose: it has to be compiled into the calling module.
    inline physx::PxFoundation& UseSystemFoundationInThisModule()
    {
        PhysXSystem* system = GetPhysXSystem();
        AZ_Assert(system && system->GetPxFoundation(), "The PhysX system and its foundation must exist before PhysX SDK use.");
        physx::PxFoundation& foundation = *system->GetPxFoundation();
        PxSetFoundationInstance(foundation);
        return foundation;
    }
} // namespace PhysX
