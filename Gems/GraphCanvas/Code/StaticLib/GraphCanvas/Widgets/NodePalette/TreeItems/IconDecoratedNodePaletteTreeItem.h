/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <GraphCanvas/GraphCanvasWidgetsAPI.h>

#include <AzCore/RTTI/RTTI.h>

#include <GraphCanvas/Components/StyleBus.h>
#include <GraphCanvas/Widgets/NodePalette/TreeItems/NodePaletteTreeItem.h>

namespace GraphCanvas
{
    class IconDecoratedNodePaletteTreeItem
        : public NodePaletteTreeItem
        , public StyleManagerNotificationBus::Handler
    {
    public:
        AZ_CLASS_ALLOCATOR(IconDecoratedNodePaletteTreeItem, AZ::SystemAllocator);
        AZ_RTTI(IconDecoratedNodePaletteTreeItem, "{674FE7BB-C15C-4532-B580-336C7C6173A3}", NodePaletteTreeItem);

        GRAPHCANVASWIDGETS_API IconDecoratedNodePaletteTreeItem(AZStd::string_view name, EditorId editorId);
        ~IconDecoratedNodePaletteTreeItem() override = default;

        GRAPHCANVASWIDGETS_API void AddIconColorPalette(const AZStd::string& colorPalette);
        
        GRAPHCANVASWIDGETS_API void OnStylesUnloaded() override;
        GRAPHCANVASWIDGETS_API void OnStylesLoaded() override;
            
    protected:

        GRAPHCANVASWIDGETS_API QVariant OnData(const QModelIndex& index, int role) const override;

        GRAPHCANVASWIDGETS_API void OnTitlePaletteChanged() override;

    private:
        PaletteIconConfiguration m_paletteConfiguration;
        const QPixmap* m_iconPixmap = nullptr;
    };
}
