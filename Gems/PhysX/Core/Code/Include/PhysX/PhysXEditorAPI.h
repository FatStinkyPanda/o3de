/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <AzCore/PlatformDef.h>

// PhysX5.Editor.Static is a shared library in non-monolithic builds and a static library in monolithic builds.
// PHYSX_EDITOR is defined for the library and the targets that link it; the runtime PhysX5 module and its tests compile
// some of the same sources (ComponentDescriptors.cpp) without it, and do not use the editor library: no import there.
#if defined(AZ_MONOLITHIC_BUILD) || !defined(PHYSX_EDITOR)
    #define PHYSX5_EDITOR_API
#elif defined(PHYSX5_EDITOR_EXPORTS)
    #define PHYSX5_EDITOR_API AZ_DLL_EXPORT
#else
    #define PHYSX5_EDITOR_API AZ_DLL_IMPORT
#endif
