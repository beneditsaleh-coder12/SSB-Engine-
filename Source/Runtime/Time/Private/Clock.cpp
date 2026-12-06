#include "../Include/SSB/Time/Clock.h"

namespace SSB
{
    Clock::Clock() noexcept
        : m_startTime{ ClockType::now() }
    {
    }

    void Clock::Reset() noexcept
    {
        m_startTime = ClockType::now();
    }

    TimeStep Clock::GetElapsedTime() const noexcept
    {
        const auto now = ClockType::now();

        const std::chrono::duration<double> elapsed =

            now - m_startTime;

        return TimeStep{ elapsed.count() };
    }

    TimeStep Clock::Restart() noexcept
    {
        const auto now = ClockType::now();

        const std::chrono::duration<double> elapsed =
            now - m_startTime;

        m_startTime = now;

        return TimeStep{ elapsed.count() };
    }
}
