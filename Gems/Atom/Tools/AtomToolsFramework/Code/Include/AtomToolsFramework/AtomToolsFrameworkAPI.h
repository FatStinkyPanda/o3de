/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <AzCore/PlatformDef.h>

// AtomToolsFramework.Static is a shared module in non-monolithic builds and a static library in monolithic builds.
#if defined(AZ_MONOLITHIC_BUILD)
    #define ATOMTOOLSFRAMEWORK_API
#else
    #if defined(ATOMTOOLSFRAMEWORK_EXPORTS)
        #define ATOMTOOLSFRAMEWORK_API AZ_DLL_EXPORT
    #else
        #define ATOMTOOLSFRAMEWORK_API AZ_DLL_IMPORT
    #endif
#endif

namespace AtomToolsFramework
{
    //! Register the library's Qt resources (rcc .qrc files compiled into this library).
    ATOMTOOLSFRAMEWORK_API void InitAtomToolsAssetBrowserResources();
    ATOMTOOLSFRAMEWORK_API void InitGraphViewResources();
    ATOMTOOLSFRAMEWORK_API void InitInspectorWidgetResources();
}
