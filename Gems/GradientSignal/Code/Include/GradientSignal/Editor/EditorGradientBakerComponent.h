/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <GradientSignal/Editor/GradientSignalEditorAPI.h>

#include <AzCore/Component/TickBus.h>
#include <AzCore/IO/Path/Path.h>
#include <AzCore/Jobs/Job.h>
#include <AzCore/Memory/PoolAllocator.h>
#include <AzCore/std/parallel/condition_variable.h>
#include <AzCore/std/parallel/mutex.h>

#include <AzToolsFramework/ToolsComponents/EditorComponentBase.h>

#include <GradientSignal/Ebuses/GradientRequestBus.h>
#include <GradientSignal/Editor/EditorGradientBakerRequestBus.h>
#include <GradientSignal/Editor/EditorGradientImageCreatorRequestBus.h>
#include <GradientSignal/Editor/EditorGradientTypeIds.h>
#include <GradientSignal/Editor/GradientPreviewer.h>
#include <GradientSignal/GradientSampler.h>

#include <LmbrCentral/Dependency/DependencyMonitor.h>
#include <LmbrCentral/Dependency/DependencyNotificationBus.h>

namespace GradientSignal
{
    class GradientBakerConfig : public AZ::ComponentConfig
    {
    public:
        AZ_CLASS_ALLOCATOR(GradientBakerConfig, AZ::SystemAllocator);
        AZ_RTTI(GradientBakerConfig, "{C43366FC-6789-4154-848D-DF0F39BAA4E6}", AZ::ComponentConfig);
        static void Reflect(AZ::ReflectContext* context);

        GradientSampler m_gradientSampler;
        AZ::EntityId m_inputBounds;
        AZ::Vector2 m_outputResolution = AZ::Vector2(512.0f);
        OutputFormat m_outputFormat = OutputFormat::R32;
        AZ::IO::Path m_outputImagePath;
    };

    class BakeImageJob
        : public AZ::Job
    {
    public:
        AZ_CLASS_ALLOCATOR(BakeImageJob, AZ::ThreadPoolAllocator);

        GRADIENTSIGNAL_EDITOR_API BakeImageJob(
            const GradientBakerConfig& configuration,
            const AZ::IO::Path& fullPath,
            AZ::Aabb inputBounds,
            AZ::EntityId boundsEntityId);

        virtual ~BakeImageJob();

        void Process() override;
        void CancelAndWait();
        GRADIENTSIGNAL_EDITOR_API void Wait();
        bool IsFinished() const;

    private:
        GradientBakerConfig m_configuration;
        AZ::IO::Path m_outputImageAbsolutePath;
        AZ::Aabb m_inputBounds;
        AZ::EntityId m_boundsEntityId;

        AZStd::mutex m_bakeImageMutex;
        AZStd::atomic_bool m_shouldCancel = false;
        AZStd::atomic_bool m_isFinished = false;
        AZStd::condition_variable m_finishedNotify;
    };

    class EditorGradientBakerComponent
        : public AzToolsFramework::Components::EditorComponentBase
        , private GradientRequestBus::Handler
        , private GradientBakerRequestBus::Handler
        , private GradientImageCreatorRequestBus::Handler
        , private LmbrCentral::DependencyNotificationBus::Handler
        , private AZ::TickBus::Handler
    {
    public:
        AZ_EDITOR_COMPONENT(
            EditorGradientBakerComponent, EditorGradientBakerComponentTypeId, AzToolsFramework::Components::EditorComponentBase);
        GRADIENTSIGNAL_EDITOR_API static void Reflect(AZ::ReflectContext* context);
        GRADIENTSIGNAL_EDITOR_API static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& services);
        GRADIENTSIGNAL_EDITOR_API static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& services);

        EditorGradientBakerComponent() = default;

        //! Component overrides ...
        GRADIENTSIGNAL_EDITOR_API void Activate() override;
        GRADIENTSIGNAL_EDITOR_API void Deactivate() override;

        //! GradientRequestBus overrides ...
        GRADIENTSIGNAL_EDITOR_API float GetValue(const GradientSampleParams& sampleParams) const override;
        GRADIENTSIGNAL_EDITOR_API void GetValues(AZStd::span<const AZ::Vector3> positions, AZStd::span<float> outValues) const override;
        GRADIENTSIGNAL_EDITOR_API bool IsEntityInHierarchy(const AZ::EntityId& entityId) const override;

        //! GradientImageCreatorRequestBus overrides ...
        GRADIENTSIGNAL_EDITOR_API AZ::Vector2 GetOutputResolution() const override;
        GRADIENTSIGNAL_EDITOR_API void SetOutputResolution(const AZ::Vector2& resolution) override;
        GRADIENTSIGNAL_EDITOR_API OutputFormat GetOutputFormat() const override;
        GRADIENTSIGNAL_EDITOR_API void SetOutputFormat(OutputFormat outputFormat) override;
        GRADIENTSIGNAL_EDITOR_API AZ::IO::Path GetOutputImagePath() const override;
        GRADIENTSIGNAL_EDITOR_API void SetOutputImagePath(const AZ::IO::Path& outputImagePath) override;

        //! GradientBakerRequestBus overrides ...
        GRADIENTSIGNAL_EDITOR_API void BakeImage() override;
        GRADIENTSIGNAL_EDITOR_API AZ::EntityId GetInputBounds() const override;
        GRADIENTSIGNAL_EDITOR_API void SetInputBounds(const AZ::EntityId& inputBounds) override;

        //! LmbrCentral::DependencyNotificationBus overrides ...
        GRADIENTSIGNAL_EDITOR_API void OnCompositionChanged() override;

        static constexpr const char* const s_categoryName = "Gradients";
        static constexpr const char* const s_componentName = "Gradient Baker";
        static constexpr const char* const s_componentDescription = "Bakes out an inbound gradient signal to a streaming image asset";
        static constexpr const char* const s_icon = "Editor/Icons/Components/GradientBaker.svg";
        static constexpr const char* const s_viewportIcon = "Editor/Icons/Components/Viewport/GradientBaker.svg";
        static constexpr const char* const s_helpUrl = "";

    protected:
        //! AZ::TickBus overrides ...
        GRADIENTSIGNAL_EDITOR_API void OnTick(float deltaTime, AZ::ScriptTimePoint time) override;

        void OnConfigurationChanged();

        void SetupDependencyMonitor();

        void StartBakeImageJob();
        bool IsBakeDisabled() const;

    private:
        GradientPreviewer m_previewer;
        GradientBakerConfig m_configuration;
        LmbrCentral::DependencyMonitor m_dependencyMonitor;
        BakeImageJob* m_bakeImageJob = nullptr;
    };
} // namespace GradientSignal
