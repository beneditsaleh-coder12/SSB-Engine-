#pragma once

#include <cstdint>

namespace SSB
{
    enum class ResourceState : std::uint8_t
    {
        Unloaded = 0,
        Loading,
        Loaded,
        Failed
    };
}
