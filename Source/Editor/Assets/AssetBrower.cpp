#include "../Assets/AssetBrower.h"

#include <algorithm>
#include <system_error>

namespace SSB::Editor
{
    bool AssetBrowser::SetRootDirectory(
        const std::filesystem::path& path)
    {
        std::error_code error;
        auto absolutePath = std::filesystem::canonical(path, error);

        if (error || !std::filesystem::is_directory(absolutePath))
            return false;

        m_RootDirectory = absolutePath;
        m_CurrentDirectory = absolutePath;


        Refresh();
        return true;
    }

    bool AssetBrowser::NavigateTo(
        const std::filesystem::path& path)
    {
        if (m_RootDirectory.empty())
            return false;

        std::error_code error;
        auto target = std::filesystem::canonical(path, error);

        if (error || !std::filesystem::is_directory(target))
            return false;

        auto relative = std::filesystem::relative(
            target, m_RootDirectory, error);


        if (error || relative.is_absolute()
            || (!relative.empty() && *relative.begin() == ".."))
            return false;

        m_CurrentDirectory = target;
        Refresh();
        return true;
    }

    bool AssetBrowser::NavigateUp()
    {
        if (m_CurrentDirectory.empty()
            || m_CurrentDirectory == m_RootDirectory)
            return false;

        return NavigateTo(m_CurrentDirectory.parent_path());

    }

    void AssetBrowser::Refresh()
    {
        m_Entries.clear();

        if (m_CurrentDirectory.empty())
            return;

        std::error_code error;

        for (std::filesystem::directory_iterator iterator(
            m_CurrentDirectory, error), end;
            !error && iterator != end;
            iterator.increment(error))
        {
            m_Entries.push_back(*iterator);
        }

        std::sort(

            m_Entries.begin(),
            m_Entries.end(),
            [](const auto& a, const auto& b)
            {
                const bool aDirectory = a.is_directory();
                const bool bDirectory = b.is_directory();

                if (aDirectory != bDirectory)
                    return aDirectory > bDirectory;

                return a.path().filename().string()
                    < b.path().filename().string();
            });
    }

    const std::filesystem::path&
        AssetBrowser::GetCurrentDirectory() const noexcept
    {

        return m_CurrentDirectory;
    }

    const std::vector<std::filesystem::directory_entry>&
        AssetBrowser::GetEntries() const noexcept
    {
        return m_Entries;
    }
}
