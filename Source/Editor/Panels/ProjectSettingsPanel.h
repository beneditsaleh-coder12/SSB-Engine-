#pragma once

#include "EditorPanel.h"

namespace SSB::Editor
{
    class ProjectSettingsPanel final : public EditorPanel
    {
    public:
        ProjectSettingsPanel() = default;

        void OnSSBUIRender(EditorContext& context) override;

        [[nodiscard]]
        std::string_view GetName() const noexcept override
        {
            return "Project Settings";
        }

    private:
        char m_ProjectName[128] = "Untitled Project";
        char m_CompanyName[128] = "SSB";
    };
}
