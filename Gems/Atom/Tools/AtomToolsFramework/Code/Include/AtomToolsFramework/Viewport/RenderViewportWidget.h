/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AtomToolsFramework/AtomToolsFrameworkAPI.h>

#include <QWidget>
#include <QElapsedTimer>
#include <Atom/RPI.Public/Base.h>
#include <AzToolsFramework/Viewport/ViewportMessages.h>
#include <AzToolsFramework/Input/QtEventToAzInputMapper.h>
#include <AzFramework/Input/Events/InputChannelEventListener.h>
#include <AzFramework/Scene/Scene.h>
#include <AzFramework/Viewport/ViewportControllerInterface.h>
#include <AzFramework/Viewport/ViewportBus.h>
#include <AzFramework/Windowing/NativeWindow.h>
#include <AzFramework/Windowing/WindowBus.h>
#include <AzCore/Component/TickBus.h>
#include <Atom/RPI.Public/AuxGeom/AuxGeomFeatureProcessorInterface.h>
#include <AtomToolsFramework/Viewport/ViewportInteractionImpl.h>

namespace AtomToolsFramework
{
    //! The RenderViewportWidget class is a Qt wrapper around an Atom viewport.
    //! RenderViewportWidget renders to an internal window using AZ::RPI::ViewportContext
    //! and delegates input via its internal ViewportControllerList.
    //! @see AZ::RPI::ViewportContext for Atom's API for setting up 
    class RenderViewportWidget
        : public QWidget
        , public AzToolsFramework::ViewportInteraction::ViewportMouseCursorRequestBus::Handler
        , public AzToolsFramework::ViewportInteraction::ViewportInteractionRequests
        , public AzFramework::WindowRequestBus::Handler
        , protected AzFramework::InputChannelEventListener
        , protected AZ::TickBus::Handler
    {
    public:
        //! Creates a RenderViewportWidget.
        //! Requires the Atom RPI to be initialized in order
        //! to internally construct an AZ::RPI::ViewportContext.
        //! If initializeViewportContext is set to false, nothing will be displayed on-screen until InitiliazeViewportContext is called.
        ATOMTOOLSFRAMEWORK_API explicit RenderViewportWidget(QWidget* parent = nullptr, bool shouldInitializeViewportContext = true);
        ATOMTOOLSFRAMEWORK_API ~RenderViewportWidget();

        //! Initializes the underlying ViewportContext, if it hasn't already been.
        //! If id is specified, the target ViewportContext will be overridden.
        //! NOTE: ViewportContext IDs must be unique.
        //! Returns true if the ViewportContext is available
        //! (i.e. GetViewportContext will return a valid pointer).
        ATOMTOOLSFRAMEWORK_API bool InitializeViewportContext(AzFramework::ViewportId id = AzFramework::InvalidViewportId);
        //! Gets the name associated with this viewport's ViewportContext.
        //! This context name can be used to adjust the current Camera
        //! independently of the underlying viewport.
        ATOMTOOLSFRAMEWORK_API AZ::Name GetCurrentContextName() const;
        //! Sets the name associated with this viewport's ViewportContext.
        //! The viewport may inherit a new Camera from the new context name.
        void SetCurrentContextName(const AZ::Name& contextName);
        //! Gets this Viewport's unique idenitifer.
        //! @see AzFramework::ViewportRequestBus
        ATOMTOOLSFRAMEWORK_API AzFramework::ViewportId GetId() const;
        //! Gets the controller list responsible for handling this viewport's input.
        //! ViewportControllerLists may be shared between viewports, so long as none
        //! of the lists contain SingleViewportControllers.
        ATOMTOOLSFRAMEWORK_API AzFramework::ViewportControllerListPtr GetControllerList();
        ATOMTOOLSFRAMEWORK_API AzFramework::ConstViewportControllerListPtr GetControllerList() const;
        //! Sets the controller list responsible for handling this viewport's input.
        //! ViewportControllerLists may be shared between viewports, so long as none
        //! of the lists contain SingleViewportControllers.
        void SetControllerList(AzFramework::ViewportControllerListPtr controllerList);
        //! Locks the target render resolution of this viewport to a given resolution.
        //! This can be used to ensure a uniform resolution for testing.
        ATOMTOOLSFRAMEWORK_API void LockRenderTargetSize(uint32_t width, uint32_t height);
        //! Allows this viewport to be freely resized.
        ATOMTOOLSFRAMEWORK_API void UnlockRenderTargetSize();
        //! Gets the underlying ViewportContext associated with this RenderViewportWidget.
        ATOMTOOLSFRAMEWORK_API AZ::RPI::ViewportContextPtr GetViewportContext();
        ATOMTOOLSFRAMEWORK_API AZ::RPI::ConstViewportContextPtr GetViewportContext() const;
        //! Creates an AZ::RPI::ScenePtr for the given scene and assigns it to the current ViewportContext.
        //! If useDefaultRenderPipeline is specified, this will initialize the scene with a rendering pipeline.
        ATOMTOOLSFRAMEWORK_API void SetScene(const AZStd::shared_ptr<AzFramework::Scene>& scene, bool useDefaultRenderPipeline = true);
        //! Gets the default camera that's been automatically registered to our ViewportContext.
        AZ::RPI::ViewPtr GetDefaultCamera();
        AZ::RPI::ConstViewPtr GetDefaultCamera() const;
        //! Sets whether or not input processing is enabled for this RenderViewportWidget.
        //! While input processing is enabled, synthetic input events may appear in OnInputChannelEventFiltered
        //! due to internal viewport input mapping via QtEventToAzInputMapper, so it may be desirable to disable
        //! camera controller input processing wholesale to avoid competing input messages.
        //! Input processing is enabled by default.
        ATOMTOOLSFRAMEWORK_API void SetInputProcessingEnabled(bool enabled);

        // ViewportInteractionRequests overrides ...
        ATOMTOOLSFRAMEWORK_API AzFramework::CameraState GetCameraState() override;
        ATOMTOOLSFRAMEWORK_API AzFramework::ScreenPoint ViewportWorldToScreen(const AZ::Vector3& worldPosition) override;
        ATOMTOOLSFRAMEWORK_API AZ::Vector3 ViewportScreenToWorld(const AzFramework::ScreenPoint& screenPosition) override;
        ATOMTOOLSFRAMEWORK_API AzToolsFramework::ViewportInteraction::ProjectedViewportRay ViewportScreenToWorldRay(
            const AzFramework::ScreenPoint& screenPosition) override;
        ATOMTOOLSFRAMEWORK_API float DeviceScalingFactor() override;

        // AzToolsFramework::ViewportInteraction::ViewportMouseCursorRequestBus::Handler overrides ...
        ATOMTOOLSFRAMEWORK_API void BeginCursorCapture() override;
        ATOMTOOLSFRAMEWORK_API void EndCursorCapture() override;
        ATOMTOOLSFRAMEWORK_API void SetCursorMode(AzToolsFramework::CursorInputMode mode) override;
        ATOMTOOLSFRAMEWORK_API bool IsMouseOver() const override;
        ATOMTOOLSFRAMEWORK_API void SetOverrideCursor(AzToolsFramework::ViewportInteraction::CursorStyleOverride cursorStyleOverride) override;
        ATOMTOOLSFRAMEWORK_API void ClearOverrideCursor() override;
        ATOMTOOLSFRAMEWORK_API AZStd::optional<AzFramework::ScreenPoint> MousePosition() const override;

        // AzFramework::WindowRequestBus::Handler overrides ...
        ATOMTOOLSFRAMEWORK_API void SetWindowTitle(const AZStd::string& title) override;
        ATOMTOOLSFRAMEWORK_API AzFramework::WindowSize GetClientAreaSize() const override;
        ATOMTOOLSFRAMEWORK_API void ResizeClientArea(AzFramework::WindowSize clientAreaSize, const AzFramework::WindowPosOptions& options) override;
        ATOMTOOLSFRAMEWORK_API bool SupportsClientAreaResize() const override;
        ATOMTOOLSFRAMEWORK_API bool GetFullScreenState() const override;
        ATOMTOOLSFRAMEWORK_API void SetFullScreenState(bool fullScreenState) override;
        ATOMTOOLSFRAMEWORK_API bool CanToggleFullScreenState() const override;
        ATOMTOOLSFRAMEWORK_API void ToggleFullScreenState() override;
        ATOMTOOLSFRAMEWORK_API AzFramework::WindowSize GetRenderResolution() const override;
        ATOMTOOLSFRAMEWORK_API void SetRenderResolution(AzFramework::WindowSize resolution) override;
        ATOMTOOLSFRAMEWORK_API float GetDpiScaleFactor() const override;
        ATOMTOOLSFRAMEWORK_API uint32_t GetSyncInterval() const override;
        ATOMTOOLSFRAMEWORK_API bool SetSyncInterval(uint32_t newSyncInterval) override;
        ATOMTOOLSFRAMEWORK_API uint32_t GetDisplayRefreshRate() const override;

    protected:
        // AzFramework::InputChannelEventListener overrides ...
        ATOMTOOLSFRAMEWORK_API bool OnInputChannelEventFiltered(const AzFramework::InputChannel& inputChannel) override;

        // AZ::TickBus::Handler overrides ...
        ATOMTOOLSFRAMEWORK_API void OnTick(float deltaTime, AZ::ScriptTimePoint time) override;

        // QWidget overrides ...
        ATOMTOOLSFRAMEWORK_API bool event(QEvent* event) override;
        ATOMTOOLSFRAMEWORK_API void enterEvent(QEnterEvent* event) override;
        ATOMTOOLSFRAMEWORK_API void leaveEvent(QEvent* event) override;
        ATOMTOOLSFRAMEWORK_API void mouseMoveEvent(QMouseEvent* mouseEvent) override;

    private:
        void SendWindowResizeEvent();
        void SendWindowCloseEvent();

        // The underlying ViewportContext, our entry-point to the Atom RPI.
        AZ::RPI::ViewportContextPtr m_viewportContext;
        // Rather than handling input and supplemental rendering within the viewport or a subclass,
        // we provide this controller list to allow handlers to listen for input and update events.
        AzFramework::ViewportControllerListPtr m_controllerList;
        // The default camera group for our viewport i.e. the one used when a camera entity hasn't been activated.
        // The group contains stereoscopic and non-stereoscopic views.
        AZ::RPI::ViewGroupPtr m_defaultCameraGroup;
        // Our viewport-local aux geom pipeline for supplemental rendering.
        AZ::RPI::AuxGeomDrawPtr m_auxGeom;
        // Tracks whether the cursor is currently over our viewport, used for mouse input event book-keeping.
        AZStd::optional<AzFramework::ScreenPoint> m_mousePosition;
        // Captures the time between our render events to give controllers a time delta.
        QElapsedTimer m_renderTimer;
        // The time of the last recorded tick event from the system tick bus.
        AZ::ScriptTimePoint m_time;
        // Maps our internal Qt events into AzFramework InputChannels for our ViewportControllerList.
        AzToolsFramework::QtEventToAzInputMapper* m_inputChannelMapper = nullptr;
        // Implementation of ViewportInteractionRequests (handles viewport picking operations).
        AZStd::unique_ptr<ViewportInteractionImpl> m_viewportInteractionImpl;
    };
} //namespace AtomToolsFramework
