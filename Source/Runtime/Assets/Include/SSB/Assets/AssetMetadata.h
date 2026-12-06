#pragma once

#include "AssetHandle.h"
#include "AssetType.h"

#include <filesystem>

namespace SSB
{
    struct AssetMetadata
    {
        AssetHandle Handle;
        AssetType Type = AssetType::Unknown;
        std::filesystem::path Path;
    };
}
