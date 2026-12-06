#pragma once

#include "EditorPanel.h"

namespace SSB::Editor
{
    class ConsolePanel final : public EditorPanel
    {
    public:
        ConsolePanel() = default;

        void OnSSBUIRender(EditorContext&context) override;

        [[nodiscard]]
        std::string_view GetName() const noexcept override
        {
            return "Console";
        }
    };
}
