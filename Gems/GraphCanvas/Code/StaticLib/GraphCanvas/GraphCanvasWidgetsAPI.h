/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <AzCore/PlatformDef.h>

// GraphCanvasWidgets is a shared module in non-monolithic builds and a static library in monolithic builds.
#if defined(AZ_MONOLITHIC_BUILD)
    #define GRAPHCANVASWIDGETS_API
#else
    #if defined(GRAPHCANVASWIDGETS_EXPORTS)
        #define GRAPHCANVASWIDGETS_API AZ_DLL_EXPORT
    #else
        #define GRAPHCANVASWIDGETS_API AZ_DLL_IMPORT
    #endif
#endif

namespace GraphCanvas
{
    //! Registers / unregisters the library's Qt resources (GraphCanvasEditorResources.qrc).
    GRAPHCANVASWIDGETS_API void InitEditorResources();
    GRAPHCANVASWIDGETS_API void CleanupEditorResources();
}
