#pragma once

#include "EditorProject.h"
#include "../Scene/EditorScene.h"

#include <atomic>
#include <filesystem>
#include <future>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace SSB::Editor
{
    class EditorContext;

    class ProjectManager
    {
    public:

        enum class OpenState { Idle, Loading, Succeeded, Failed };

        explicit ProjectManager(EditorContext& context);

        bool CreateProject(
            const std::filesystem::path& parentDirectory,
            const std::string& projectName
        );

        bool OpenProject(
            const std::filesystem::path& projectFile
        );

        bool BeginOpenProject(const std::filesystem::path& projectFile);
        OpenState PollOpenProject();
        [[nodiscard]] float GetOpenProgress() const noexcept;
        [[nodiscard]] const std::string& GetOpenError() const noexcept;

        bool SaveActiveProject();

        void CloseProject();

        bool HasActiveProject() const noexcept;

        [[nodiscard]] const std::vector<std::filesystem::path>& GetRecentProjects() const noexcept;
        void ReloadRecentProjects();

        EditorProject* GetActiveProject() noexcept;
        const EditorProject* GetActiveProject() const noexcept;

    private:
        struct ProjectLoadResult {
            EditorProject Project;
            EditorScene Scene;
            bool HasScene = false;
            std::string Error;

            ProjectLoadResult() = delete;

            ProjectLoadResult(EditorProject project, EditorScene scene,
                bool hasScene, std::string error)
                : Project(std::move(project))
                , Scene(std::move(scene))
                , HasScene(hasScene)
                , Error(std::move(error))
            {
            }

            ProjectLoadResult(const ProjectLoadResult&) = default;
            ProjectLoadResult(ProjectLoadResult&&) noexcept = default;
            ProjectLoadResult& operator=(const ProjectLoadResult&) = default;
            ProjectLoadResult& operator=(ProjectLoadResult&&) noexcept = default;
        };

        static ProjectLoadResult PrepareOpenProject(
            const std::filesystem::path& projectFile,
            const std::shared_ptr<std::atomic<float>>& progress);
        void CommitOpenProject(ProjectLoadResult result);
        static bool IsValidProjectName(
            const std::string& projectName
        );

        static bool CreateProjectDirectories(
            const EditorProject& project,
            std::string& errorMessage
        );

        void ReportError(const std::string& message);
        void ReportInfo(const std::string& message);
        void AddRecentProject(const std::filesystem::path& projectFile);
        void LoadRecentProjects();
        void SaveRecentProjects() const;

    private:

        EditorContext& m_Context;
        std::unique_ptr<EditorProject> m_ActiveProject;
        std::vector<std::filesystem::path> m_RecentProjects;
        std::future<ProjectLoadResult> m_OpenFuture;
        std::shared_ptr<std::atomic<float>> m_OpenProgress;
        OpenState m_OpenState = OpenState::Idle;
        std::string m_OpenError;
    };
}
