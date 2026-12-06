#pragma once

#include <cstdint>

namespace SSB
{
    enum class AssetType : std::uint8_t
    {
        Unknown = 0,
        Texture,
        Shader,
        Model,
        Material,
        Audio,
        Binary
    };
}
