#pragma once
#include "EditorPanel.h"
namespace SSB::Editor {
class HomePanel final : public EditorPanel {
public:
    HomePanel() { m_IsOpen=true; }
    void OnSSBUIRender(EditorContext& context) override;
    [[nodiscard]] std::string_view GetName() const noexcept override { return "Home"; }
};
}
