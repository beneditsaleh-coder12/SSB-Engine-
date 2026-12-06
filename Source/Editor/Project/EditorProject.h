#pragma once

#include <filesystem>
#include <string>
#include <string_view>

namespace SSB::Editor
{
    class EditorProject
    {
    public:
        EditorProject() = default;

        EditorProject(
            std::string name,
            const std::filesystem::path& rootDirectory
        );

        // Informations générales
        const std::string& GetName() const

            noexcept;
        void SetName(std::string name);

        const std::filesystem::path& GetRootDirectory() const noexcept;
        void SetRootDirectory(const std::filesystem::path& path);

        const std::filesystem::path& GetProjectFilePath() const noexcept;
        void SetProjectFilePath(const std::filesystem::path& path);

        // Répertoires du projet
        std::filesystem::path GetAssetsDirectory() const;
        std::filesystem::path GetScenesDirectory() const;
        std::filesystem::path GetSourceDirectory() const;
        std::filesystem::path

            GetConfigDirectory() const;

        // Scène de démarrage
        const std::filesystem::path& GetStartupScene() const noexcept;
        void SetStartupScene(const std::filesystem::path& scenePath);

        // Version du format de projet
        static constexpr unsigned int GetFormatVersion() noexcept
        {
            return 1;
        }

        bool IsValid() const noexcept;

    private:
        std::string m_Name;

        std::filesystem::path m_RootDirectory;

        std::filesystem::path m_ProjectFilePath;

        std::filesystem::path m_StartupScene =
            "Scenes/Main.ssbscene";
    };
}
