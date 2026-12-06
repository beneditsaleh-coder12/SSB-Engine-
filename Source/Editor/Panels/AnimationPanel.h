#pragma once
#include "EditorPanel.h"
#include <cstdint>
namespace SSB::Editor {
class AnimationPanel final : public EditorPanel {
public:
    void OnSSBUIRender(EditorContext& context) override;
    [[nodiscard]] std::string_view GetName() const noexcept override { return "Animation"; }
private:
    char m_clipName[96]{};
    char m_assetPath[256]="Animations/NewClip.ssbAnim";
    float m_timelineTime{};
    std::uint64_t m_clipOwner{};
};
}
