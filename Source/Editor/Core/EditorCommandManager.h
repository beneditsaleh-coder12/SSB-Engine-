#pragma once

#include "EditorCommand.h"

#include <cstddef>
#include <memory>
#include <vector>

namespace SSB::Editor
{
    class EditorCommandManager
    {
    public:
        EditorCommandManager() = default;
        ~EditorCommandManager() = default;

        EditorCommandManager(const EditorCommandManager&) = delete;
        EditorCommandManager& operator=(const EditorCommandManager&) = delete;


        bool ExecuteCommand(std::unique_ptr<EditorCommand> command);

        bool Undo();
        bool Redo();

        void Clear();

        [[nodiscard]]
        bool CanUndo() const noexcept;

        [[nodiscard]]
        bool CanRedo() const noexcept;

        [[nodiscard]]
        std::size_t GetUndoCount() const noexcept;

        [[nodiscard]]

        std::size_t GetRedoCount() const noexcept;

    private:
        std::vector<std::unique_ptr<EditorCommand>> m_UndoStack;
        std::vector<std::unique_ptr<EditorCommand>> m_RedoStack;
    };
}
