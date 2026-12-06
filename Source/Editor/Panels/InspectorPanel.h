#pragma once

#include "EditorPanel.h"
#include "../Renderer/MaterialPreviewRenderer.h"

namespace SSB::Editor
{
    class InspectorPanel final : public EditorPanel
    {
    public:
        InspectorPanel() = default;

        void OnSSBUIRender(EditorContext& context) override;

        [[nodiscard]]
        std::string_view GetName() const noexcept override

        {
            return "Inspector";
        }

    private:
        MaterialPreviewRenderer m_MaterialPreview;
        bool m_MaterialPreviewLit = true;
    };
}
