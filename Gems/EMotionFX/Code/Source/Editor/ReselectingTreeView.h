/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <Integration/EMotionFXEditorAPI.h>

#include <QTreeView>

namespace EMotionFX
{
    // A QTreeView subclass that emits selectionChanged whenever it gains focus
    class EMSTUDIO_API ReselectingTreeView
        : public QTreeView
    {
        Q_OBJECT

    public:
        void focusInEvent(QFocusEvent* event) override;

        void RecursiveGetAllChildren(const QModelIndex& index, QModelIndexList& outIndicies);
    };
} // namespace EMotionFX
