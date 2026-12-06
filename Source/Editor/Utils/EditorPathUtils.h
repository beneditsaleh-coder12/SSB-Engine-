#pragma once

#include <filesystem>
#include <string>

namespace SSB::Editor::EditorPathUtils
{
    [[nodiscard]]
    bool Exists(const std::filesystem::path& path);

    [[nodiscard]]
    bool IsDirectory(const std::filesystem::path& path);

    [[nodiscard]]
    bool IsFile(const std::filesystem::path&

        path);

    [[nodiscard]]
    std::string GetExtension(const std::filesystem::path& path);

    [[nodiscard]]
    std::string GetFilename(const std::filesystem::path& path);

    [[nodiscard]]
    std::filesystem::path Normalize(const std::filesystem::path& path);

    [[nodiscard]]
    std::filesystem::path GetAbsolute(const std::filesystem::path& path);
}
