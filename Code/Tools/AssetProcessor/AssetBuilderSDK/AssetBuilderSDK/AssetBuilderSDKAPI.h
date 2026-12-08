/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <AzCore/PlatformDef.h>

// AssetBuilderSDK is a shared module in non-monolithic builds and a static library in monolithic builds.
#if defined(AZ_MONOLITHIC_BUILD)
    #define ASSETBUILDERSDK_API
#else
    #if defined(ASSETBUILDERSDK_EXPORTS)
        #define ASSETBUILDERSDK_API AZ_DLL_EXPORT
    #else
        #define ASSETBUILDERSDK_API AZ_DLL_IMPORT
    #endif
#endif
