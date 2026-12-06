#pragma once

#include "TimeAPI.h"

namespace SSB
{
    class SSB_TIME_API TimeStep
    {
    public:
        constexpr TimeStep() noexcept = default;

        explicit constexpr TimeStep(double seconds) noexcept
            : m_seconds{ seconds }
        {
        }

        constexpr double GetSeconds() const

            noexcept
        {
            return m_seconds;
        }

        constexpr double GetMilliseconds() const noexcept
        {
            return m_seconds * 1000.0;
        }

        constexpr double GetMicroseconds() const noexcept
        {
            return m_seconds * 1000000.0;
        }

        constexpr float GetSecondsFloat() const noexcept
        {
            return

                static_cast<float>(m_seconds);
        }

    private:
        double m_seconds{ 0.0 };
    };
}
