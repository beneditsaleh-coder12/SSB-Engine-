#pragma once

#include "TimeAPI.h"
#include "TimeStep.h"

#include <chrono>

namespace SSB
{
    class SSB_TIME_API Clock
    {
    public:
        Clock() noexcept;

        void Reset() noexcept;

        TimeStep GetElapsedTime() const noexcept;

        TimeStep Restart() noexcept;


    private:
        using ClockType = std::chrono::steady_clock;

        ClockType::time_point m_startTime;
    };
}
