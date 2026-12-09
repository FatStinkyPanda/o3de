/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <AzCore/PlatformDef.h>

// ScriptCanvas.Editor.Static is a shared module in non-monolithic builds and a static library in monolithic builds.
#if defined(AZ_MONOLITHIC_BUILD)
    #define SCRIPTCANVAS_EDITOR_API
#elif defined(SCRIPTCANVAS_EDITOR_EXPORTS)
    #define SCRIPTCANVAS_EDITOR_API AZ_DLL_EXPORT
#else
    #define SCRIPTCANVAS_EDITOR_API AZ_DLL_IMPORT
#endif

namespace ScriptCanvasEditor
{
    //! Registers / unregisters the library's Qt resources (Editor/View/Windows/ScriptCanvasEditorResources.qrc).
    SCRIPTCANVAS_EDITOR_API void InitResources();
    SCRIPTCANVAS_EDITOR_API void CleanupResources();
}
