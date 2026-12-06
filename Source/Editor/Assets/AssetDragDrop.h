#pragma once

#include <filesystem>
#include <string_view>

namespace SSB::Editor
{

    class AssetDragDrop
    {
    public:
        static constexpr std::string_view PayloadType =
            "SSB_ASSET_PATH";

        static bool BeginDrag(
            const std::filesystem::path& assetPath);

        static bool AcceptDrop(
            std::filesystem::path& outputPath);
    };
}
