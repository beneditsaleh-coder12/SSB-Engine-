#include "EditorPathUtils.h"

namespace SSB::Editor::EditorPathUtils
{
    bool Exists(const std::filesystem::path& path)
    {
        return std::filesystem::exists(path);
    }

    bool IsDirectory(const std::filesystem::path& path)

    {
        return std::filesystem::is_directory(path);
    }

    bool IsFile(const std::filesystem::path& path)
    {
        return std::filesystem::is_regular_file(path);
    }

    std::string GetExtension(const std::filesystem::path& path)
    {
        return path.extension().string();
    }

    std::string GetFilename(const std::filesystem::path& path)
    {

        return path.filename().string();
    }

    std::filesystem::path Normalize(const std::filesystem::path& path)
    {
        return path.lexically_normal();
    }

    std::filesystem::path GetAbsolute(const std::filesystem::path& path)
    {
        return std::filesystem::absolute(path).lexically_normal();
    }
}
