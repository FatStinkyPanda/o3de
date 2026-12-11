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
    struct SpawnLifetime {
        using DataType = SpawnLifetime;
        SIMUCORE_PARTICLE_API static void Execute(const SpawnLifetime* data, const SpawnInfo& info, Particle& particle);
        SIMUCORE_PARTICLE_API static void UpdateDistPtr(SpawnLifetime* data, const Distribution& distribution);

        ValueObjFloat lifeTime { 0.0f };
    };
}

