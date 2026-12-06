#pragma once
#include "InputAPI.h"
#include "TouchSystem.h"

namespace SSB::Input {
struct NormalizedRect { float X{}, Y{}, Width{0.25f}, Height{0.35f}; };
struct Axis2D { float X{}, Y{}; };
class SSB_INPUT_API VirtualJoystick {
public:
    explicit VirtualJoystick(NormalizedRect area = {}) : m_area(area) {}
    void SetArea(NormalizedRect area) noexcept { m_area=area; }
    void SetDeadZone(float zone) noexcept;
    void Update(const TouchSystem& touch) noexcept;
    [[nodiscard]] Axis2D GetAxis() const noexcept { return m_axis; }
    [[nodiscard]] bool IsActive() const noexcept { return m_active; }
private:
    NormalizedRect m_area{}; Axis2D m_axis{}; float m_deadZone{0.12f}; bool m_active{};
};
}
