/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <AzCore/PlatformDef.h>

// EMotionFX.Editor.Static is a shared module in non-monolithic builds and a static library in monolithic builds.
// It also compiles the runtime sources that EMotionFX.Static compiles, so headers shared by both libraries use this macro:
// it exports/imports only where EMOTIONFXANIMATION_EDITOR is defined (the editor library and the modules that link it)
// and is empty everywhere else.
#if defined(AZ_MONOLITHIC_BUILD) || !defined(EMOTIONFXANIMATION_EDITOR)
    #define EMSTUDIO_API
#elif defined(EMSTUDIO_DLL_EXPORT)
    #define EMSTUDIO_API AZ_DLL_EXPORT
#else
    #define EMSTUDIO_API AZ_DLL_IMPORT
#endif
