/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AtomToolsFramework/AtomToolsFrameworkAPI.h>

#include <AtomToolsFramework/Document/AtomToolsDocumentRequestBus.h>
#include <AzCore/IO/Path/Path.h>
#include <AzCore/RTTI/RTTI.h>
#include <AzToolsFramework/API/EditorAssetSystemAPI.h>

namespace AZ::RPI::MaterialUtils
{
    using ImportedJsonFiles = AZStd::unordered_set<AZ::IO::Path>;
}

namespace AtomToolsFramework
{
    //! AtomToolsDocument is intended to be used as a base class for a tools' concrete document types.
    //! It implements most of the basic functionality expected by AtomToolsDocumentRequestBus, validating file paths, file types, providing
    //! support for undo, redo, and other operations.
    //! A derived class should override functions to build document type info, populate object info, load, save, track undo and redo data
    //! specific to that document type.
    class AtomToolsDocument
        : public AtomToolsDocumentRequestBus::Handler
        , private AzToolsFramework::AssetSystemBus::Handler
    {
    public:
        AZ_RTTI(AtomToolsDocument, "{7E6CA0C4-077C-4849-B24C-6796AF3B640B}");
        AZ_CLASS_ALLOCATOR(AtomToolsDocument, AZ::SystemAllocator);
        AZ_DISABLE_COPY_MOVE(AtomToolsDocument);

        static void Reflect(AZ::ReflectContext* context);

        AtomToolsDocument() = default;
        ATOMTOOLSFRAMEWORK_API AtomToolsDocument(const AZ::Crc32& toolId, const DocumentTypeInfo& documentTypeInfo);
        ATOMTOOLSFRAMEWORK_API virtual ~AtomToolsDocument();

        // AtomToolsDocumentRequestBus::Handler overrides...
        ATOMTOOLSFRAMEWORK_API const DocumentTypeInfo& GetDocumentTypeInfo() const override;
        ATOMTOOLSFRAMEWORK_API DocumentObjectInfoVector GetObjectInfo() const override;
        ATOMTOOLSFRAMEWORK_API const AZ::Uuid& GetId() const override;
        ATOMTOOLSFRAMEWORK_API const AZStd::string& GetAbsolutePath() const override;
        ATOMTOOLSFRAMEWORK_API bool Open(const AZStd::string& loadPath) override;
        ATOMTOOLSFRAMEWORK_API bool Reopen() override;
        ATOMTOOLSFRAMEWORK_API bool Save() override;
        ATOMTOOLSFRAMEWORK_API bool SaveAsCopy(const AZStd::string& savePath) override;
        ATOMTOOLSFRAMEWORK_API bool SaveAsChild(const AZStd::string& savePath) override;
        ATOMTOOLSFRAMEWORK_API bool Close() override;
        ATOMTOOLSFRAMEWORK_API void Clear() override;
        ATOMTOOLSFRAMEWORK_API bool IsOpen() const override;
        ATOMTOOLSFRAMEWORK_API bool IsModified() const override;
        ATOMTOOLSFRAMEWORK_API bool CanSaveAsChild() const override;
        ATOMTOOLSFRAMEWORK_API bool CanUndo() const override;
        ATOMTOOLSFRAMEWORK_API bool CanRedo() const override;
        ATOMTOOLSFRAMEWORK_API bool Undo() override;
        ATOMTOOLSFRAMEWORK_API bool Redo() override;
        ATOMTOOLSFRAMEWORK_API bool BeginEdit() override;
        ATOMTOOLSFRAMEWORK_API bool EndEdit() override;

    protected:
        ATOMTOOLSFRAMEWORK_API virtual bool OpenSucceeded();
        ATOMTOOLSFRAMEWORK_API virtual bool OpenFailed();

        ATOMTOOLSFRAMEWORK_API virtual bool SaveSucceeded();
        ATOMTOOLSFRAMEWORK_API virtual bool SaveFailed();

        //! Record state that needs to be restored after a document is reopened.
        //! This can be overridden to record additional data.
        ATOMTOOLSFRAMEWORK_API virtual bool ReopenRecordState();

        //! Restore state that was recorded prior to document being reloaded.
        //! This can be overridden to restore additional data.
        ATOMTOOLSFRAMEWORK_API virtual bool ReopenRestoreState();

        const AZ::Crc32 m_toolId = {};

        const DocumentTypeInfo m_documentTypeInfo = {};

        //! The unique id of this document, used for all bus notifications and requests.
        const AZ::Uuid m_id = AZ::Uuid::CreateRandom();

        //! The absolute path to the document source file.
        AZStd::string m_absolutePath;

        //! The normalized, absolute path where the document will be saved.
        AZStd::string m_savePathNormalized;

        //! This contains absolute paths of other source files that affect this document.
        //! If any of the source files in this container are modified, the document system is notified to reload this document.
        AZ::RPI::MaterialUtils::ImportedJsonFiles m_sourceDependencies;

        //! If this flag is true then the next source file change notification for this document will be ignored.
        bool m_ignoreSourceFileChangeToSelf = false;

        // Variables needed for tracking the undo and redo state of this document

        // Function to be bound for undo and redo
        using UndoRedoFunction = AZStd::function<void()>;

        // A pair of functions, where first is the undo operation and second is the redo operation
        using UndoRedoFunctionPair = AZStd::pair<UndoRedoFunction, UndoRedoFunction>;

        // Container for all of the active undo and redo functions and state
        using UndoRedoHistory = AZStd::vector<UndoRedoFunctionPair>;

        // Container of undo commands
        UndoRedoHistory m_undoHistory;
        UndoRedoHistory m_undoHistoryBeforeReopen;

        // The current position in the undo redo history
        int m_undoHistoryIndex = {};
        int m_undoHistoryIndexBeforeReopen = {};

        //! Add new undo redo command functions at the current position in the undo history.
        ATOMTOOLSFRAMEWORK_API void AddUndoRedoHistory(const UndoRedoFunction& undoCommand, const UndoRedoFunction& redoCommand);

        // AzToolsFramework::AssetSystemBus::Handler overrides...
        ATOMTOOLSFRAMEWORK_API void SourceFileChanged(AZStd::string relativePath, AZStd::string scanFolder, AZ::Uuid sourceUUID) override;
    };
} // namespace AtomToolsFramework
