#pragma once
#include "InputAPI.h"
#include <SDL3/SDL_events.h>
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace SSB::Input {
struct TouchPoint { SDL_FingerID ID{}; float X{}, Y{}, DeltaX{}, DeltaY{}, Pressure{}; };
struct TouchGesture { float PanX{}, PanY{}, PinchDelta{}; bool Tap{}, DoubleTap{}; };
// SDL coordinates are normalized to [0,1], independent of device resolution.
class SSB_INPUT_API TouchSystem {
public:
    void BeginFrame() noexcept;
    void ProcessEvent(const SDL_Event& event);
    void Reset() noexcept;
    [[nodiscard]] const std::vector<TouchPoint>& GetTouches() const noexcept { return m_points; }
    [[nodiscard]] const TouchGesture& GetGesture() const noexcept { return m_gesture; }
    [[nodiscard]] bool IsTouching() const noexcept { return !m_points.empty(); }
private:
    struct Finger { TouchPoint Point{}; float StartX{}, StartY{}; };
    std::unordered_map<SDL_FingerID, Finger> m_fingers{};
    std::vector<TouchPoint> m_points{};
    TouchGesture m_gesture{};
    float m_previousPinchDistance{};
    std::uint64_t m_lastTapTick{};
};
}
