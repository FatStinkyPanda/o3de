/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <LmbrCentral/LmbrCentralAPI.h>

namespace AZ
{
    class ReflectContext;
}

namespace LmbrCentral
{
    struct ReflectScriptableEvents
    {
        LMBRCENTRAL_API static void Reflect(AZ::ReflectContext* context);
    };
}
