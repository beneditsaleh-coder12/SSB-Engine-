#include "../Include/SSB/Time/FrameTimer.h"

namespace SSB
{
    FrameTimer::FrameTimer() noexcept
    {
        Reset();
    }

    TimeStep FrameTimer::Tick() noexcept
    {
        const auto now = ClockType::now();

        const std::chrono::duration<double>

            delta =
            now - m_previousFrameTime;

        m_deltaTime = TimeStep{ delta.count() };

        m_previousFrameTime = now;

        ++m_frameCount;
        ++m_fpsFrameCount;

        const std::chrono::duration<double> fpsElapsed =
            now - m_fpsUpdateTime;

        if (fpsElapsed.count() >= 1.0)
        {
            m_fps = static_cast<double>(m_fpsFrameCount)
                / fpsElapsed.count();

            m_fpsFrameCount = 0;
            m_fpsUpdateTime = now;
        }

        return m_deltaTime;
    }

    TimeStep FrameTimer::GetDeltaTime() const noexcept
    {
        return m_deltaTime;
    }

    TimeStep FrameTimer::GetTotalTime() const noexcept
    {
        const auto now = ClockType::now();

        const std::chrono::duration<double> elapsed =
            now - m_startTime;


        return TimeStep{ elapsed.count() };
    }

    double FrameTimer::GetFPS() const noexcept
    {
        return m_fps;
    }

    std::uint64_t FrameTimer::GetFrameCount() const noexcept
    {
        return m_frameCount;
    }

    void FrameTimer::Reset() noexcept
    {
        const auto now = ClockType::now();

        m_startTime = now;
        m_previousFrameTime = now;
        m_fpsUpdateTime = now;

        m_deltaTime = TimeStep{};
        m_fps = 0.0;
        m_frameCount = 0;
        m_fpsFrameCount = 0;
    }
}
