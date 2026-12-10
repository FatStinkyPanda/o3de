/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <Atom/Feature/Base.h>

#include <AzCore/Component/Component.h>

namespace AZ
{
    namespace Render
    {
        class SkinnedMeshVertexStreamProperties;
        class SkinnedMeshOutputStreamManager;

        class SkinnedMeshSystemComponent
            : public Component
        {
        public:
            AZ_COMPONENT(SkinnedMeshSystemComponent, "{5B36DCDC-9120-4C12-8594-8D0F8E9A7197}");

            ATOM_FEATURE_COMMON_API SkinnedMeshSystemComponent();
            ~SkinnedMeshSystemComponent();

            ATOM_FEATURE_COMMON_API static void Reflect(ReflectContext* context);

            ATOM_FEATURE_COMMON_API static void GetProvidedServices(ComponentDescriptor::DependencyArrayType& provided);
            ATOM_FEATURE_COMMON_API static void GetIncompatibleServices(ComponentDescriptor::DependencyArrayType& incompatible);
            ATOM_FEATURE_COMMON_API static void GetRequiredServices(ComponentDescriptor::DependencyArrayType& required);

        protected:
        
            ////////////////////////////////////////////////////////////////////////
            // Component interface implementation
            void Init() override;
            void Activate() override;
            void Deactivate() override;
            ////////////////////////////////////////////////////////////////////////

            AZStd::unique_ptr<SkinnedMeshVertexStreamProperties> m_vertexStreamProperties;
            AZStd::unique_ptr<SkinnedMeshOutputStreamManager> m_outputStreamManager;
        };
    } // End Render namespace
} // End AZ namespace
