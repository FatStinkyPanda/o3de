/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <Maestro/MaestroAPI.h>

#include <AzCore/std/smart_ptr/unique_ptr.h>
#include <AzCore/Component/Component.h>
#include <CrySystemBus.h>

#include "Cinematics/Movie.h"
#include "Maestro/MaestroBus.h"

namespace Maestro
{
    class MaestroAllocatorComponent
        : public AZ::Component
    {
    public:
        AZ_COMPONENT(MaestroAllocatorComponent, "{3636E0F4-5208-450F-83F4-BE09F6EE7FBC}", AZ::Component);
        MAESTRO_API static void Reflect(AZ::ReflectContext* context);
        MAESTRO_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);

        MaestroAllocatorComponent() = default;
        ~MaestroAllocatorComponent() override = default;

        MAESTRO_API void Activate() override;
        MAESTRO_API void Deactivate() override;
    };

    //////////////////////////////////////////////////////////////////////////
    class MaestroSystemComponent
        : public AZ::Component
        , protected MaestroRequestBus::Handler
        , protected CrySystemEventBus::Handler
    {
    public:
        AZ_COMPONENT(MaestroSystemComponent, "{47991994-4417-4CD7-AE0B-FEF1C8720766}");

        MaestroSystemComponent() = default;
        // The MaestroSystemComponent is a singleton, so should never by copied.
        MaestroSystemComponent(const MaestroSystemComponent&) = delete;

        MAESTRO_API static void Reflect(AZ::ReflectContext* context);

        MAESTRO_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        MAESTRO_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
        MAESTRO_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
        MAESTRO_API static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);

    protected:
        ////////////////////////////////////////////////////////////////////////
        // MaestroRequestBus interface implementation

        ////////////////////////////////////////////////////////////////////////

        // CrySystemEventBus ///////////////////////////////////////////////////////
        MAESTRO_API void OnCrySystemInitialized(ISystem& system, const SSystemInitParams&) override;
        MAESTRO_API virtual void OnCrySystemShutdown(ISystem&) override;
        ////////////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // AZ::Component interface implementation
        MAESTRO_API void Init() override;
        MAESTRO_API void Activate() override;
        MAESTRO_API void Deactivate() override;
        ////////////////////////////////////////////////////////////////////////

    private:
        // singletons representing the movie system
        AZStd::unique_ptr<CMovieSystem> m_movieSystem;
    };
}
