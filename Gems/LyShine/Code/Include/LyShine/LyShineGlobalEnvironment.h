/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <LyShine/LyShineAPI.h>

struct SSystemGlobalEnvironment;

namespace LyShine
{
    //! In non-monolithic builds LyShine.Static is a shared module of its own, with its own copy of the legacy gEnv
    //! pointer. LyShineSystemComponent, compiled into the LyShine gem modules, sets the module's copy when CrySystem has
    //! initialized; it sets the library's copy with this at the same point, before it creates CLyShine.
    LYSHINE_API void SetStaticLibraryGlobalEnvironment(SSystemGlobalEnvironment* environment);
} // namespace LyShine
