/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AtomLyIntegration/CommonFeatures/CommonFeaturesAtomAPI.h>

#include <AtomLyIntegration/CommonFeatures/Debug/RenderDebugBus.h>
#include <AtomLyIntegration/CommonFeatures/Debug/RenderDebugComponentConfig.h>

#include <Atom/Feature/Debug/RenderDebugSettingsInterface.h>
#include <Atom/Feature/Debug/RenderDebugSettingsInterface.h>
#include <Atom/Feature/Debug/RenderDebugFeatureProcessorInterface.h>

namespace AZ::Render
{
    class RenderDebugComponentController final
        : public RenderDebugRequestBus::Handler
    {
    public:
        friend class RenderDebugEditorComponent;

        AZ_TYPE_INFO(AZ::Render::RenderDebugComponentController, "{365E4B90-7145-4803-B990-B6D3E0C4B80B}");
        static void Reflect(AZ::ReflectContext* context);
        COMMONFEATURESATOM_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        COMMONFEATURESATOM_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
        COMMONFEATURESATOM_API static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);

        RenderDebugComponentController() = default;
        COMMONFEATURESATOM_API RenderDebugComponentController(const RenderDebugComponentConfig& config);

        COMMONFEATURESATOM_API void Activate(EntityId entityId);
        COMMONFEATURESATOM_API void Deactivate();
        COMMONFEATURESATOM_API void SetConfiguration(const RenderDebugComponentConfig& config);
        COMMONFEATURESATOM_API const RenderDebugComponentConfig& GetConfiguration() const;

        // Auto-gen function override declarations (functions definitions in .cpp)...
#define AZ_GFX_PARAM_FUNCTION_API COMMONFEATURESATOM_API
#include <Atom/Feature/ParamMacros/StartParamFunctionsOverride.inl>
#include <Atom/Feature/Debug/RenderDebugParams.inl>
#include <Atom/Feature/ParamMacros/EndParams.inl>

    private:
        AZ_DISABLE_COPY(RenderDebugComponentController);

        COMMONFEATURESATOM_API void OnConfigChanged();

        RenderDebugSettingsInterface* m_renderDebugSettingsInterface = nullptr;
        RenderDebugComponentConfig m_configuration;
        EntityId m_entityId;
    };

}
