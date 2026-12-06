#pragma once

#include <cstdint>

namespace SSB
{
    enum class MemoryTag : std::uint8_t
    {
        Unknown = 0,
        Core,
        Renderer,
        Assets,
        Audio,
        Physics,
        Gameplay,
        Temporary
    };
}
