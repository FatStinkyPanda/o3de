/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <particle/core/SimuCoreParticleAPI.h>

#include "particle/core/Particle.h"

namespace SimuCore::ParticleCore {
    struct SpawnLocationEvent {
        using DataType = SpawnLocationEvent;
        SIMUCORE_PARTICLE_API static void Execute(const SpawnLocationEvent* data, const SpawnInfo& info, const Particle& particle);
        SIMUCORE_PARTICLE_API static void UpdateDistPtr(const SpawnLocationEvent* data, const Distribution& distribution);

        bool whetherSendEvent = true;
    };
}

