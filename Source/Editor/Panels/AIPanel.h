#pragma once
#include "EditorPanel.h"
namespace SSB::Editor {
class AIPanel final : public EditorPanel {
public:
    void OnSSBUIRender(EditorContext& context) override;
    [[nodiscard]] std::string_view GetName() const noexcept override { return "AI"; }
};
}
