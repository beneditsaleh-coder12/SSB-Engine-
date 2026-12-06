#pragma once

#include <filesystem>
#include <string>

namespace SSB::Editor
{

    class AssetImporterUI
    {
    public:
        bool ImportFile(
            const std::filesystem::path& source,
            const std::filesystem::path& assetsDirectory,
            std::string& errorMessage);

    private:
        static bool IsInsideDirectory(
            const std::filesystem::path& file,
            const std::filesystem::path& directory);
    };
}
