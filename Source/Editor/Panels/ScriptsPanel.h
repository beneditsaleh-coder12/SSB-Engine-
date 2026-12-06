#pragma once

#include "EditorPanel.h"

namespace SSB::Editor {

class ScriptsPanel final : public EditorPanel {
public:
    ScriptsPanel() { m_IsOpen = false; }
    void OnSSBUIRender(EditorContext& context) override;
    [[nodiscard]] std::string_view GetName() const noexcept override { return "Scripts"; }
};

}
