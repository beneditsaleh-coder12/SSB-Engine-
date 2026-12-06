#include "AssetImporterUI.h"

#include <system_error>

namespace SSB::Editor
{
    bool AssetImporterUI::ImportFile(
        const std::filesystem::path& source,
        const std::filesystem::path& assetsDirectory,
        std::string& errorMessage)
    {
        errorMessage.clear();

        std::error_code error;

        const auto sourcePath =
            std::filesystem::canonical(source,

                error);

        if (error || !std::filesystem::is_regular_file(sourcePath))
        {
            errorMessage = "Source asset is not a valid file.";
            return false;
        }

        std::filesystem::create_directories(
            assetsDirectory, error);

        if (error)
        {
            errorMessage = "Unable to create Assets directory.";
            return false;
        }

        const auto destinationDirectory =

            std::filesystem::canonical(assetsDirectory, error);

        if (error)
        {
            errorMessage = "Unable to resolve Assets directory.";
            return false;
        }

        if (IsInsideDirectory(sourcePath, destinationDirectory))
        {
            errorMessage = "Asset is already inside the project.";
            return false;
        }

        auto destination =
            destinationDirectory /

            sourcePath.filename();

        if (std::filesystem::exists(destination, error))
        {
            errorMessage = "An asset with this filename already exists.";
            return false;
        }

        std::filesystem::copy_file(
            sourcePath,
            destination,
            std::filesystem::copy_options::none,
            error);

        if (error)
        {
            errorMessage = "Asset import failed: " + error.message();
            return false;

        }

        return true;
    }

    bool AssetImporterUI::IsInsideDirectory(
        const std::filesystem::path& file,
        const std::filesystem::path& directory)
    {
        std::error_code error;

        const auto relative =
            std::filesystem::relative(file, directory, error);

        if (error || relative.empty() || relative.is_absolute())
            return false;

        return *relative.begin() != "..";
    }

}







