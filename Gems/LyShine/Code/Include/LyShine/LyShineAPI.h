/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <AzCore/PlatformDef.h>

// LyShine.Static is a shared module in non-monolithic builds and a static library in monolithic builds.
#if defined(AZ_MONOLITHIC_BUILD)
    #define LYSHINE_API
#else
    #if defined(LYSHINE_EXPORTS)
        #define LYSHINE_API AZ_DLL_EXPORT
    #else
        #define LYSHINE_API AZ_DLL_IMPORT
    #endif
#endif
