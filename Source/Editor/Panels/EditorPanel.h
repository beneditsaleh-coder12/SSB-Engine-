#pragma once

#include <string_view>

namespace SSB::Editor
{
    class EditorContext;

    class EditorPanel
    {
    public:
        virtual ~EditorPanel() = default;

        EditorPanel(const EditorPanel&) = delete;
        EditorPanel& operator=(const EditorPanel&) = delete;

        virtual void OnSSBUIRender(EditorContext& context) = 0;


        [[nodiscard]]
        virtual std::string_view GetName() const noexcept = 0;

        [[nodiscard]]
        bool IsOpen() const noexcept
        {
            return m_IsOpen;
        }

        void SetOpen(bool open) noexcept
        {
            m_IsOpen = open;
        }

        [[nodiscard]] bool* GetOpenState() noexcept
        {
            return &m_IsOpen;
        }

    protected:
        EditorPanel() = default;

        bool m_IsOpen = true;
    };

}


