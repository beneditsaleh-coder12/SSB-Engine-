#pragma once

#include "EditorPanel.h"

namespace SSB::Editor
{
    class SceneSettingsPanel final : public EditorPanel
    {
    public:
        SceneSettingsPanel() = default;

        void OnSSBUIRender(EditorContext& context) override;

        [[nodiscard]]
        std::string_view GetName() const noexcept override

        {
            return "Scene Settings";
        }

    private:
        float m_AmbientColor[3] =
        {
            0.20f,
            0.20f,
            0.20f
        };

        float m_Exposure = 1.0f;
        bool m_UseEnvironmentLighting = true;
    };
}
