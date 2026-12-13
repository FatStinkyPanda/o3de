/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <Maestro/MaestroAPI.h>

struct SSystemGlobalEnvironment;

namespace Maestro
{
    //! In non-monolithic builds Maestro.Static is a shared library of its own, with its own copy of the legacy gEnv
    //! pointer. The CrySystem hooks of a gem module set only the module's copy, so the Maestro gem modules set the
    //! library's copy with this, alongside their own: before CrySystem initializes, and back to null after it shuts down.
    MAESTRO_API void SetStaticLibraryGlobalEnvironment(SSystemGlobalEnvironment* environment);
} // namespace Maestro
