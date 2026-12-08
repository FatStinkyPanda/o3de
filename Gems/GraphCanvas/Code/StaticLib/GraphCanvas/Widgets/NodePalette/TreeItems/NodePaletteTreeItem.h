/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <GraphCanvas/GraphCanvasWidgetsAPI.h>

#include <AzCore/PlatformIncl.h>

#include <AzCore/RTTI/RTTI.h>
#include <AzCore/std/string/string.h>
#include <AzCore/std/string/string_view.h>

#include <GraphCanvas/Widgets/GraphCanvasTreeItem.h>
#include <GraphCanvas/Editor/EditorTypes.h>
#include <AzCore/IO/Path/Path.h>

namespace GraphCanvas
{
    class NodePaletteTreeItem
        : public GraphCanvasTreeItem
    {
    public:
        AZ_CLASS_ALLOCATOR(NodePaletteTreeItem, AZ::SystemAllocator);
        AZ_RTTI(NodePaletteTreeItem, "{D1BAAF63-F823-4D2A-8F55-01AC2A659FF5}", GraphCanvas::GraphCanvasTreeItem);

        static constexpr const char* DefaultNodeTitlePalette = "DefaultNodeTitlePalette";

        enum Column
        {
            IndexForce = -1,
            Name,
            Customization,

            Count
        };

        static const int k_defaultItemOrdering;

        GRAPHCANVASWIDGETS_API NodePaletteTreeItem(AZStd::string_view name, EditorId editorId);
        ~NodePaletteTreeItem() = default;
        
        GRAPHCANVASWIDGETS_API const QString& GetName() const;
        GRAPHCANVASWIDGETS_API int GetColumnCount() const override final;
        
        GRAPHCANVASWIDGETS_API QVariant Data(const QModelIndex& index, int role) const override final;
        GRAPHCANVASWIDGETS_API Qt::ItemFlags Flags(const QModelIndex& index) const override final;

        GRAPHCANVASWIDGETS_API void SetToolTip(const QString& toolTip);

        GRAPHCANVASWIDGETS_API void SetItemOrdering(int ordering);

        GRAPHCANVASWIDGETS_API void SetStyleOverride(const AZStd::string& styleOverride);
        GRAPHCANVASWIDGETS_API const AZStd::string& GetStyleOverride() const;

        GRAPHCANVASWIDGETS_API void SetTitlePalette(const AZStd::string& palette, bool force = false);
        GRAPHCANVASWIDGETS_API const AZStd::string& GetTitlePalette() const;

        // General Purpose flags for passing along state from the TreeView into the items
        void SetHovered(bool hovered);
        GRAPHCANVASWIDGETS_API bool IsHovered() const;

        void SetSelected(bool selected);
        bool IsSelected() const;

        GRAPHCANVASWIDGETS_API void SetEnabled(bool enabled);
        GRAPHCANVASWIDGETS_API bool IsEnabled() const;

        void SetHighlight(const AZStd::pair<int, int>& highlight);
        bool HasHighlight() const;

        const AZStd::pair<int, int>& GetHighlight() const;
        void ClearHighlight();

        void SignalClicked(int row);
        bool SignalDoubleClicked(int row);

        GRAPHCANVASWIDGETS_API void ClearError();

        GRAPHCANVASWIDGETS_API bool HasError() const;

        GRAPHCANVASWIDGETS_API void SetError(const AZStd::string& errorString);

        virtual AZ::IO::Path GetTranslationDataPath() const { return AZ::IO::Path(); }
        virtual void GenerateTranslationData() {}

    protected:

        GRAPHCANVASWIDGETS_API void PreOnChildAdded(GraphCanvasTreeItem* item) override;
        
        GRAPHCANVASWIDGETS_API void SetName(const QString& name);

        const EditorId& GetEditorId() const;

        // Child Overrides
        GRAPHCANVASWIDGETS_API bool LessThan(const GraphCanvasTreeItem* graphItem) const override;
        GRAPHCANVASWIDGETS_API virtual QVariant OnData(const QModelIndex& index, int role) const;
        GRAPHCANVASWIDGETS_API virtual Qt::ItemFlags OnFlags() const;

        GRAPHCANVASWIDGETS_API virtual void OnStyleOverrideChange();
        GRAPHCANVASWIDGETS_API virtual void OnTitlePaletteChanged();

        GRAPHCANVASWIDGETS_API virtual void OnHoverStateChanged();
        GRAPHCANVASWIDGETS_API virtual void OnSelectionStateChanged();
        GRAPHCANVASWIDGETS_API virtual void OnEnabledStateChanged();

        GRAPHCANVASWIDGETS_API virtual void OnClicked(int row);
        GRAPHCANVASWIDGETS_API virtual bool OnDoubleClicked(int row);
        ////

    private:

        // Error Display
        QString m_errorString;

        AZStd::string m_styleOverride;
        AZStd::string m_palette;

        EditorId m_editorId;

        QString m_name;
        QString m_toolTip;

        bool m_selected;
        bool m_hovered;
        bool m_enabled;

        AZStd::pair<int, int> m_highlight;

        int m_ordering;
    };
    
    
}
