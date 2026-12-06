#include "AssetThumbnail.h"

#include <algorithm>
#include <unordered_map>

namespace SSB::Editor
{
    AssetType AssetThumbnail::DetectType(
        const std::filesystem::path& path)
    {
        std::string extension = path.extension().string();

        std::transform(
            extension.begin(), extension.end(),
            extension.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

        static const

            std::unordered_map<std::string, AssetType> types =
        {
            { ".png", AssetType::Image },
            { ".jpg", AssetType::Image },
            { ".jpeg", AssetType::Image },
            { ".bmp", AssetType::Image },
            { ".tga", AssetType::Image },
            { ".webp", AssetType::Image },

            { ".wav", AssetType::Audio },
            { ".mp3", AssetType::Audio },
            { ".ogg", AssetType::Audio },

            { ".obj", AssetType::Model },
            { ".fbx", AssetType::Model },
            { ".gltf", AssetType::Model },
            { ".glb", AssetType::Model },

            { ".ssbmat", AssetType::Material },
            { ".ssbscene", AssetType::Scene },
            { ".cpp", AssetType::Script },

            { ".h", AssetType::Script },
            { ".hpp", AssetType::Script },
            { ".ttf", AssetType::Font },
            { ".otf", AssetType::Font }
        };

        const auto iterator = types.find(extension);

        return iterator != types.end()
            ? iterator->second
            : AssetType::Unknown;
    }

    std::string AssetThumbnail::GetTypeLabel(AssetType type)
    {
        switch (type)
        {
        case AssetType::Image:    return

            "Image";
        case AssetType::Audio:    return "Audio";
        case AssetType::Model:    return "Model";
        case AssetType::Material: return "Material";
        case AssetType::Scene:    return "Scene";
        case AssetType::Script:   return "Script";
        case AssetType::Font:     return "Font";
        default:                  return "Unknown";
        }
    }

    bool AssetThumbnail::IsSupported(
        const std::filesystem::path& path)
    {
        return DetectType(path) !=

            AssetType::Unknown;
    }
}






