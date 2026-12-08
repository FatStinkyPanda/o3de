/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <LyShine/LyShineAPI.h>

#include <LyShine/IDraw2d.h>
#include <AzCore/Serialization/SerializeContext.h>
#include <LyShine/Bus/UiTransform2dBus.h>
#include <LyShine/Bus/UiLayoutBus.h>

namespace UiSerialize
{
    //! Define the Cry and UI types for the AZ Serialize system
    LYSHINE_API void ReflectUiTypes(AZ::ReflectContext* context);

    //! Wrapper class for animation system data file. This allows us to use the old Cry
    //! serialize for the animation data
    class AnimationData
    {
    public:
        virtual ~AnimationData() { }
        AZ_CLASS_ALLOCATOR(AnimationData, AZ::SystemAllocator);
        AZ_RTTI(AnimationData, "{FDC58CF7-8109-48F2-8D5D-BCBAF774ABB7}");
        AZStd::string m_serializeData;
    };

    //! Helper function for version conversion
    bool MoveToInteractableStateActions(
        AZ::SerializeContext& context,
        AZ::SerializeContext::DataElementNode& srcClassElement,
        const char* stateActionsElementName,
        const char* colorElementName,
        const char* alphaElementName,
        const char* spriteElementName);

    //! Setters for anchors
    LYSHINE_API void SetAnchorLeft(UiTransform2dInterface::Anchors* anchor, float left);
    LYSHINE_API void SetAnchorTop(UiTransform2dInterface::Anchors* anchor, float top);
    LYSHINE_API void SetAnchorRight(UiTransform2dInterface::Anchors* anchor, float right);
    LYSHINE_API void SetAnchorBottom(UiTransform2dInterface::Anchors* anchor, float bottom);
    LYSHINE_API void SetAnchors(UiTransform2dInterface::Anchors* anchor, float left, float top, float right, float bottom);

    //! Setters for offsets
    LYSHINE_API void SetOffsetLeft(UiTransform2dInterface::Offsets* offset, float left);
    LYSHINE_API void SetOffsetTop(UiTransform2dInterface::Offsets* offset, float top);
    LYSHINE_API void SetOffsetRight(UiTransform2dInterface::Offsets* offset, float right);
    LYSHINE_API void SetOffsetBottom(UiTransform2dInterface::Offsets* offset, float bottom);
    LYSHINE_API void SetOffsets(UiTransform2dInterface::Offsets* offset, float left, float top, float right, float bottom);

    //! Setters for padding
    LYSHINE_API void SetPaddingLeft(UiLayoutInterface::Padding* anchor, int left);
    LYSHINE_API void SetPaddingTop(UiLayoutInterface::Padding* anchor, int top);
    LYSHINE_API void SetPaddingRight(UiLayoutInterface::Padding* anchor, int right);
    LYSHINE_API void SetPaddingBottom(UiLayoutInterface::Padding* anchor, int bottom);
    LYSHINE_API void SetPadding(UiLayoutInterface::Padding* anchor, int left, int top, int right, int bottom);
}
