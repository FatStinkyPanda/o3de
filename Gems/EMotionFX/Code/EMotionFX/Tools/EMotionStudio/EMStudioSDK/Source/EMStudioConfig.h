/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <QString>

#include <Integration/EMotionFXEditorAPI.h>

namespace EMStudio
{
    //! Registers / unregisters the library's Qt resources (Assets/Editor/Images/Icons/Resources.qrc).
    EMSTUDIO_API void InitResources();
    EMSTUDIO_API void CleanupResources();
}

// memory categories
enum
{
    MEMCATEGORY_EMSTUDIOSDK                     = 991,
    MEMCATEGORY_EMSTUDIOSDK_CUSTOMWIDGETS       = 950,
    MEMCATEGORY_EMSTUDIOSDK_RENDERPLUGINBASE    = 952,
};

#define SHOW_REALTIMEINTERFACE_PERFORMANCEINFO
