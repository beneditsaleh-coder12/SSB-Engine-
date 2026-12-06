#pragma once

#include <filesystem>
#include <vector>

namespace SSB::Editor
{
    class AssetBrowser
    {
    public:
        bool SetRootDirectory(const std::filesystem::path& path);
        bool NavigateTo(const std::filesystem::path& path);
        bool NavigateUp();

        void Refresh();

        const std::filesystem::path& GetCurrentDirectory() const noexcept;
        const

            std::vector<std::filesystem::directory_entry>&
            GetEntries() const noexcept;

    private:
        std::filesystem::path m_RootDirectory;
        std::filesystem::path m_CurrentDirectory;

        std::vector<std::filesystem::directory_entry> m_Entries;
    };
}
