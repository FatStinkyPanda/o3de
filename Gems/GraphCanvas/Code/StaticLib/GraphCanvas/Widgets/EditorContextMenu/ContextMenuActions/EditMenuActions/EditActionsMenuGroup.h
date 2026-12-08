/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <GraphCanvas/GraphCanvasWidgetsAPI.h>

#include <GraphCanvas/Widgets/EditorContextMenu/ContextMenuActions/ContextMenuAction.h>
#include <GraphCanvas/Widgets/EditorContextMenu/EditorContextMenu.h>

namespace GraphCanvas
{
    class EditActionsMenuGroup
    {
    public:
        AZ_CLASS_ALLOCATOR(EditActionsMenuGroup, AZ::SystemAllocator);
        
        EditActionsMenuGroup();
        GRAPHCANVASWIDGETS_API ~EditActionsMenuGroup();

        void PopulateMenu(EditorContextMenu* parent);
    
        GRAPHCANVASWIDGETS_API void SetCutEnabled(bool enabled);
        GRAPHCANVASWIDGETS_API void SetCopyEnabled(bool enabled);
        GRAPHCANVASWIDGETS_API void SetPasteEnabled(bool enabled);
        GRAPHCANVASWIDGETS_API void SetDeleteEnabled(bool enabled);
        GRAPHCANVASWIDGETS_API void SetDuplicateEnabled(bool enabled);
        
    private:
    
        ContextMenuAction* m_cutAction;
        ContextMenuAction* m_copyAction;
        ContextMenuAction* m_pasteAction;
        ContextMenuAction* m_deleteAction;
        ContextMenuAction* m_duplicateAction;
    };
}
