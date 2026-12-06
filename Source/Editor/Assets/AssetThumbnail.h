#pragma once

#include <filesystem>
#include <string>

namespace SSB::Editor
{
    enum class AssetType
    {
        Unknown,
        Image,
        Audio,
        Model,
        Material,
        Scene,
        Script,
        Font
    };


    class AssetThumbnail
    {
    public:
        static AssetType DetectType(
            const std::filesystem::path& path);

        static std::string GetTypeLabel(AssetType type);

        static bool IsSupported(
            const std::filesystem::path& path);
    };
}
