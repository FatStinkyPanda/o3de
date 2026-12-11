/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <AzCore/PlatformDef.h>

// SimuCoreParticleModules.Static is a shared library in non-monolithic builds and a static library in monolithic builds.
#if defined(AZ_MONOLITHIC_BUILD)
    #define SIMUCORE_PARTICLE_API
#elif defined(SIMUCORE_PARTICLE_EXPORTS)
    #define SIMUCORE_PARTICLE_API AZ_DLL_EXPORT
#else
    #define SIMUCORE_PARTICLE_API AZ_DLL_IMPORT
#endif
