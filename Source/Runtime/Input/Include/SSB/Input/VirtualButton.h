#pragma once
#include "InputAPI.h"
#include "TouchSystem.h"
#include "VirtualJoystick.h"
namespace SSB::Input {
class SSB_INPUT_API VirtualButton {
public:
    explicit VirtualButton(NormalizedRect area);
    void SetArea(NormalizedRect area) noexcept { m_area=area; }
    void Update(const TouchSystem& touch) noexcept;
    [[nodiscard]] bool IsHeld() const noexcept { return m_held; }
    [[nodiscard]] bool WasPressed() const noexcept { return m_held&&!m_previous; }
    [[nodiscard]] bool WasReleased() const noexcept { return !m_held&&m_previous; }
private: NormalizedRect m_area{}; bool m_held{},m_previous{};
};
}
