#pragma once

#include "EditorPanel.h"

namespace SSB::Editor
{
    class HierarchyPanel final : public EditorPanel
    {
    public:
        HierarchyPanel() = default;

        void OnSSBUIRender(EditorContext& context) override;

        [[nodiscard]]
        std::string_view GetName() const noexcept override
        {

            return "Hierarchy";
        }
    };
}
