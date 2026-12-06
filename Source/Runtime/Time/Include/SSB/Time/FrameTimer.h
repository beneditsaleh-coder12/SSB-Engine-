#pragma once

#include "TimeAPI.h"
#include "TimeStep.h"

#include <chrono>
#include <cstdint>

namespace SSB
{
    class SSB_TIME_API FrameTimer
    {
    public:
        FrameTimer() noexcept;

        TimeStep Tick() noexcept;

        TimeStep GetDeltaTime() const noexcept;

        TimeStep GetTotalTime() const noexcept;

        double GetFPS() const noexcept;

        std::uint64_t GetFrameCount() const noexcept;

        void Reset() noexcept;

    private:
        using ClockType = std::chrono::steady_clock;

        ClockType::time_point m_startTime;
        ClockType::time_point m_previousFrameTime;
        ClockType::time_point m_fpsUpdateTime;

        TimeStep m_deltaTime{};


        double m_fps{ 0.0 };
        std::uint64_t m_frameCount{ 0 };
        std::uint64_t m_fpsFrameCount{ 0 };
    };
}
