/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <GraphModel/GraphModelAPI.h>

#include <AzCore/Component/Component.h>

// Graph Model
#include <GraphModel/Integration/GraphControllerManager.h>

namespace GraphModel
{
    class GraphModelSystemComponent : public AZ::Component
    {
    public:
        AZ_COMPONENT(GraphModelSystemComponent, "{58CE2D43-2DDC-4CEB-BB9F-61B77C50C35D}");

        GRAPHMODEL_API static void Reflect(AZ::ReflectContext* context);

        GRAPHMODEL_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        GRAPHMODEL_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
        GRAPHMODEL_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
        GRAPHMODEL_API static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);

    protected:
        ////////////////////////////////////////////////////////////////////////
        // AZ::Component interface implementation
        GRAPHMODEL_API void Init() override;
        GRAPHMODEL_API void Activate() override;
        GRAPHMODEL_API void Deactivate() override;
        ////////////////////////////////////////////////////////////////////////

    private:
        AZStd::unique_ptr<GraphModelIntegration::GraphControllerManager> m_graphControllerManager;
    };
} // namespace GraphModel
