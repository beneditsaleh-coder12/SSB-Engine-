#pragma once

#include <cstdint>

namespace SSB
{
    enum class JobPriority : std::uint8_t
    {
        Low = 0,
        Normal,
        High,
        Critical
    };

    enum class JobShutdownMode : std::uint8_t
    {
        Drain,
        CancelPending
    };
}
