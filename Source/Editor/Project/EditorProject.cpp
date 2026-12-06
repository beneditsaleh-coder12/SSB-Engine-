#include "EditorProject.h"

#include <utility>

namespace SSB::Editor
{
    EditorProject::EditorProject(
        std::string name,
        const std::filesystem::path& rootDirectory
    )
        : m_Name(std::move(name)),
        m_RootDirectory(rootDirectory)
    {
        m_ProjectFilePath =
            m_RootDirectory / (m_Name + ".ssbproject");
    }

    const std::string& EditorProject::GetName() const noexcept
    {
        return m_Name;
    }

    void EditorProject::SetName(std::string name)
    {
        m_Name = std::move(name);
    }

    const std::filesystem::path&
        EditorProject::GetRootDirectory() const noexcept
    {
        return m_RootDirectory;
    }

    void EditorProject::SetRootDirectory(
        const std::filesystem::path& path

    )
    {
        m_RootDirectory = path;
    }

    const std::filesystem::path&
        EditorProject::GetProjectFilePath() const noexcept
    {
        return m_ProjectFilePath;
    }

    void EditorProject::SetProjectFilePath(
        const std::filesystem::path& path
    )
    {
        m_ProjectFilePath = path;
    }

    std::filesystem::path
        EditorProject::GetAssetsDirectory() const

    {
        return m_RootDirectory / "Assets";
    }

    std::filesystem::path
        EditorProject::GetScenesDirectory() const
    {
        return m_RootDirectory / "Scenes";
    }

    std::filesystem::path
        EditorProject::GetSourceDirectory() const
    {
        return m_RootDirectory / "Source";
    }

    std::filesystem::path
        EditorProject::GetConfigDirectory() const
    {
        return m_RootDirectory / "Config";

    }

    const std::filesystem::path&
        EditorProject::GetStartupScene() const noexcept
    {
        return m_StartupScene;
    }

    void EditorProject::SetStartupScene(
        const std::filesystem::path& scenePath
    )
    {
        m_StartupScene = scenePath;
    }

    bool EditorProject::IsValid() const noexcept
    {
        return !m_Name.empty()
            && !m_RootDirectory.empty()

            && !m_ProjectFilePath.empty();
    }
}


