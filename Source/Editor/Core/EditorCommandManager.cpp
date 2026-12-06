#include "EditorCommandManager.h"

namespace SSB::Editor
{
    bool EditorCommandManager::ExecuteCommand(
        std::unique_ptr<EditorCommand> command)
    {
        if (!command)
            return false;

        if (!command->Execute())
            return false;

        m_UndoStack.push_back(std::move(command));
        m_RedoStack.clear();

        return true;
    }

    bool EditorCommandManager::Undo()
    {
        if (m_UndoStack.empty())
            return false;

        auto command = std::move(m_UndoStack.back());
        m_UndoStack.pop_back();

        if (!command->Undo())
        {
            m_UndoStack.push_back(std::move(command));
            return false;

        }

        m_RedoStack.push_back(std::move(command));

        return true;
    }

    bool EditorCommandManager::Redo()
    {
        if (m_RedoStack.empty())
            return false;

        auto command = std::move(m_RedoStack.back());
        m_RedoStack.pop_back();

        if (!command->Execute())
        {


            m_RedoStack.push_back(std::move(command));
            return false;
        }

        m_UndoStack.push_back(std::move(command));

        return true;
    }

    void EditorCommandManager::Clear()
    {
        m_UndoStack.clear();
        m_RedoStack.clear();
    }

    bool EditorCommandManager::CanUndo() const noexcept

    {
        return !m_UndoStack.empty();
    }

    bool EditorCommandManager::CanRedo() const noexcept
    {
        return !m_RedoStack.empty();
    }

    std::size_t EditorCommandManager::GetUndoCount() const noexcept
    {
        return m_UndoStack.size();
    }

    std::size_t EditorCommandManager::GetRedoCount() const noexcept

    {
        return m_RedoStack.size();
    }
}
