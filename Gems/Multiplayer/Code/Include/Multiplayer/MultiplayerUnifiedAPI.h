/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <AzCore/PlatformDef.h>

// Multiplayer.Unified.Static is a shared library in non-monolithic builds. Multiplayer.Client.Static and
// Multiplayer.Server.Static compile the same files and stay static: for them and their users (no
// MULTIPLAYER_UNIFIED_LIBRARY) the macro is empty, as it is in monolithic builds.
#if defined(AZ_MONOLITHIC_BUILD) || !defined(MULTIPLAYER_UNIFIED_LIBRARY)
    #define MULTIPLAYER_UNIFIED_API
#elif defined(MULTIPLAYER_UNIFIED_EXPORTS)
    #define MULTIPLAYER_UNIFIED_API AZ_DLL_EXPORT
#else
    #define MULTIPLAYER_UNIFIED_API AZ_DLL_IMPORT
#endif
