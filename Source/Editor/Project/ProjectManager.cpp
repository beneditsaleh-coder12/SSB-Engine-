#include "ProjectManager.h"

#include "ProjectSerializer.h"
#include "../Scene/EditorSceneSerializer.h"
#include "../Core/EditorContext.h"
#include <SDL3/SDL.h>

#include <cctype>
#include <fstream>
#include <chrono>
#include <memory>
#include <system_error>
#include <thread>
#include <utility>

namespace SSB::Editor
{
    ProjectManager::ProjectManager(EditorContext& context)
        : m_Context(context)
    {
    }

    bool ProjectManager::CreateProject(

        const std::filesystem::path& parentDirectory,
        const std::string& projectName
    )
    {
        if (m_ActiveProject && !SaveActiveProject())
            return false;
        if (!IsValidProjectName(projectName))
        {
            ReportError("Invalid project name.");
            return false;
        }

        if (parentDirectory.empty())
        {
            ReportError("Project parent directory is empty.");
            return false;
        }

        std::error_code error;

        const auto parent =

            std::filesystem::absolute(parentDirectory, error);

        if (error)
        {
            ReportError("Unable to resolve project parent directory.");
            return false;
        }

        if (!std::filesystem::is_directory(parent, error) || error)
        {
            ReportError("Project parent directory does not exist.");
            return false;
        }

        const auto projectRoot = parent / projectName;


        if (std::filesystem::exists(projectRoot, error) || error)
        {
            ReportError("A directory with this project name already exists.");
            return false;
        }

        EditorProject project(projectName, projectRoot);

        std::string errorMessage;

        if (!CreateProjectDirectories(project, errorMessage))
        {
            ReportError(errorMessage);

            std::error_code cleanupError;


            std::filesystem::remove_all(projectRoot, cleanupError);

            return false;
        }

        if (!ProjectSerializer::Serialize(project, errorMessage))
        {
            ReportError(errorMessage);

            std::error_code cleanupError;
            std::filesystem::remove_all(projectRoot, cleanupError);

            return false;
        }

        m_ActiveProject =


            std::make_unique<EditorProject>(std::move(project));
        AddRecentProject(m_ActiveProject->GetProjectFilePath());

        m_Context.SetProjectRoot(
            m_ActiveProject->GetRootDirectory()
        );
        m_Context.CreateDefaultScene();
        if (!SaveActiveProject())
            m_Context.AddLog(EditorLogLevel::Warning, "Project opened, but the starter scene could not be saved yet.");

        m_Context.SetStatusMessage(
            "Project created: " + projectName
        );

        ReportInfo("Project created successfully: " + projectName);

        return true;
    }

    bool ProjectManager::OpenProject(
        const std::filesystem::path& projectFile
    )
    {
        if (!BeginOpenProject(projectFile))
            return false;
        while (PollOpenProject() == OpenState::Loading)
            std::this_thread::yield();
        return m_OpenState == OpenState::Succeeded;
    }

    ProjectManager::ProjectLoadResult ProjectManager::PrepareOpenProject(
        const std::filesystem::path& projectFile,
        const std::shared_ptr<std::atomic<float>>& progress)
    {
        ProjectLoadResult result{EditorProject{}, EditorScene{"Loading Scene"}, false, {}};
        const auto setProgress = [&](float value) {
            if (progress) progress->store(value, std::memory_order_relaxed);
        };
        if (projectFile.empty()) {
            result.Error = "Project file path is empty.";
            return result;
        }
        setProgress(0.05f);
        if (!ProjectSerializer::Deserialize(projectFile, result.Project, result.Error))
            return result;
        setProgress(0.25f);

        std::error_code error;
        if (!std::filesystem::is_directory(result.Project.GetRootDirectory(), error) || error) {
            result.Error = "Project root directory does not exist.";
            return result;
        }
        if (!CreateProjectDirectories(result.Project, result.Error))
            return result;
        setProgress(0.48f);

        const auto scenePath = result.Project.GetRootDirectory() / result.Project.GetStartupScene();
        result.HasScene = std::filesystem::is_regular_file(scenePath, error) && !error;
        if (result.HasScene && !EditorSceneSerializer::Load(scenePath, result.Scene,
            result.Project.GetRootDirectory(), result.Error)) {
            result.Error = "Project scene could not be loaded: " + result.Error;
            return result;
        }
        setProgress(0.88f);
        return result;
    }

    void ProjectManager::CommitOpenProject(ProjectLoadResult result)
    {
        m_ActiveProject = std::make_unique<EditorProject>(std::move(result.Project));
        AddRecentProject(m_ActiveProject->GetProjectFilePath());
        m_Context.SetProjectRoot(m_ActiveProject->GetRootDirectory());
        m_Context.SetActiveScenePath(m_ActiveProject->GetRootDirectory() / m_ActiveProject->GetStartupScene());
        if (result.HasScene) {
            m_Context.GetScene() = std::move(result.Scene);
        } else {
            m_Context.CreateDefaultScene();
            if (!SaveActiveProject())
                m_Context.AddLog(EditorLogLevel::Warning,
                    "Project opened with a starter scene that could not be saved yet.");
        }
        m_Context.ClearSelection();
        m_Context.SetStatusMessage("Project opened: " + m_ActiveProject->GetName());
        ReportInfo("Project opened successfully: " + m_ActiveProject->GetName());
    }

    bool ProjectManager::BeginOpenProject(const std::filesystem::path& projectFile)
    {
        if (m_OpenState == OpenState::Loading) {
            ReportError("A project is already loading.");
            return false;
        }
        if (m_Context.GetRuntime())
            m_Context.StopRuntime();
        if (m_ActiveProject && !SaveActiveProject())
            return false;
        m_OpenError.clear();
        m_OpenProgress = std::make_shared<std::atomic<float>>(0.0f);
        const auto progress = m_OpenProgress;
        m_OpenState = OpenState::Loading;
        m_OpenFuture = std::async(std::launch::async, [projectFile, progress] {
            return PrepareOpenProject(projectFile, progress);
        });
        m_Context.SetStatusMessage("Loading project and startup scene...");
        return true;
    }

    ProjectManager::OpenState ProjectManager::PollOpenProject()
    {
        if (m_OpenState != OpenState::Loading || !m_OpenFuture.valid())
            return m_OpenState;
        if (m_OpenFuture.wait_for(std::chrono::seconds(0)) != std::future_status::ready)
            return OpenState::Loading;
        ProjectLoadResult result = m_OpenFuture.get();
        if (!result.Error.empty()) {
            m_OpenError = std::move(result.Error);
            ReportError(m_OpenError);
            m_OpenState = OpenState::Failed;
            return m_OpenState;
        }
        if (m_OpenProgress)
            m_OpenProgress->store(0.95f, std::memory_order_relaxed);
        CommitOpenProject(std::move(result));
        if (m_OpenProgress)
            m_OpenProgress->store(1.0f, std::memory_order_relaxed);
        m_OpenState = OpenState::Succeeded;
        return m_OpenState;
    }

    float ProjectManager::GetOpenProgress() const noexcept
    {
        return m_OpenProgress ? m_OpenProgress->load(std::memory_order_relaxed) : 0.0f;
    }

    const std::string& ProjectManager::GetOpenError() const noexcept
    {
        return m_OpenError;
    }

    bool ProjectManager::SaveActiveProject()
    {
        if (!m_ActiveProject)
        {
            ReportError("There is no active project to save.");

            return false;
        }

        std::string errorMessage;
        const auto scenePath = m_Context.GetActiveScenePath().empty()
            ? m_ActiveProject->GetRootDirectory() / m_ActiveProject->GetStartupScene()
            : m_Context.GetActiveScenePath();
        if (!EditorSceneSerializer::Save(m_Context.GetScene(), scenePath,
            m_ActiveProject->GetRootDirectory(), errorMessage)) {
            ReportError(errorMessage);
            return false;
        }
        std::error_code relativeError;
        const auto startupScene = std::filesystem::relative(scenePath,
            m_ActiveProject->GetRootDirectory(), relativeError);
        m_ActiveProject->SetStartupScene(relativeError ? scenePath : startupScene);
        if (!ProjectSerializer::Serialize(*m_ActiveProject, errorMessage)) {
            ReportError(errorMessage);
            return false;
        }

        m_Context.SetStatusMessage("Project saved.");

        ReportInfo(
            "Project saved: " + m_ActiveProject->GetName()
        );


        return true;
    }

    void ProjectManager::CloseProject()
    {
        if (!m_ActiveProject)
        {
            return;
        }

        const std::string projectName =
            m_ActiveProject->GetName();

        if (!SaveActiveProject())
            return;

        m_ActiveProject.reset();

        m_Context.SetProjectRoot({});
        m_Context.SetActiveScenePath({});
        m_Context.SetSelectedPath({});
        m_Context.SetStatusMessage("No project open.");

        ReportInfo("Project closed: " + projectName);
    }

    bool ProjectManager::HasActiveProject() const noexcept
    {
        return static_cast<bool>(m_ActiveProject);
    }

    const std::vector<std::filesystem::path>& ProjectManager::GetRecentProjects() const noexcept
    {
        return m_RecentProjects;
    }

    void ProjectManager::ReloadRecentProjects()
    {
        m_RecentProjects.clear();
        LoadRecentProjects();
    }

    void ProjectManager::AddRecentProject(const std::filesystem::path& projectFile)
    {
        if (projectFile.empty())
            return;
        std::error_code error;
        const auto normalized = std::filesystem::weakly_canonical(projectFile, error);
        const auto value = error ? std::filesystem::absolute(projectFile, error) : normalized;
        if (error)
            return;
        std::erase_if(m_RecentProjects, [&](const std::filesystem::path& candidate) {
            std::error_code compareError;
            return std::filesystem::equivalent(candidate, value, compareError) && !compareError;
        });
        m_RecentProjects.insert(m_RecentProjects.begin(), value);
        if (m_RecentProjects.size() > 12)
            m_RecentProjects.resize(12);
        SaveRecentProjects();
    }

    void ProjectManager::LoadRecentProjects()
    {
        std::unique_ptr<const char, void(*)(const char*)> preferences(
            SDL_GetPrefPath("SSB", "SSB Engine"),
            [](const char* path) { SDL_free(const_cast<char*>(path)); });
        if (!preferences)
            return;
        const std::filesystem::path directory(preferences.get());
        std::ifstream input(directory / "recent-projects.txt");
        std::string line;
        while (std::getline(input, line) && m_RecentProjects.size() < 12) {
            if (line.empty())
                continue;
            std::filesystem::path projectFile(line);
            std::error_code error;
            if (std::filesystem::is_regular_file(projectFile, error) && !error)
                m_RecentProjects.push_back(std::move(projectFile));
        }
    }

    void ProjectManager::SaveRecentProjects() const
    {
        std::unique_ptr<const char, void(*)(const char*)> preferences(
            SDL_GetPrefPath("SSB", "SSB Engine"),
            [](const char* path) { SDL_free(const_cast<char*>(path)); });
        if (!preferences)
            return;
        const std::filesystem::path directory(preferences.get());
        std::error_code error;
        std::filesystem::create_directories(directory, error);
        if (error)
            return;
        std::ofstream output(directory / "recent-projects.txt", std::ios::trunc);
        for (const auto& path : m_RecentProjects)
            output << path.string() << '\n';
    }

    EditorProject* ProjectManager::GetActiveProject() noexcept
    {
        return m_ActiveProject.get();
    }

    const EditorProject*
        ProjectManager::GetActiveProject()

        const noexcept
    {
        return m_ActiveProject.get();
    }

    bool ProjectManager::IsValidProjectName(
        const std::string& projectName
    )
    {
        if (projectName.empty()
            || projectName == "."
            || projectName == "..")
        {
            return false;
        }

        for (unsigned char character : projectName)
        {
            if (character < 32)

            {
                return false;
            }

            switch (character)
            {
            case '<':
            case '>':
            case ':':
            case '"':
            case '/':
            case '\\':
            case '|':
            case '?':
            case '*':
                return false;

            default:
                break;
            }
        }


        // Windows ne permet pas certains noms de fichiers.
        const auto dotPosition = projectName.find('.');

        const std::string baseName =
            projectName.substr(0, dotPosition);

        std::string upperName;
        upperName.reserve(baseName.size());

        for (unsigned char character : baseName)
        {
            upperName.push_back(
                static_cast<char>(std::toupper(character))
            );
        }

        if (upperName == "CON"
            || upperName == "PRN"
            || upperName == "AUX"
            || upperName == "NUL")
        {
            return false;
        }

        if (upperName.size() == 4)
        {
            const std::string prefix = upperName.substr(0, 3);
            const char suffix = upperName[3];

            if ((prefix == "COM" || prefix == "LPT")
                && suffix >= '1' && suffix <= '9')
            {
                return false;
            }
        }

        return true;
    }

    bool ProjectManager::CreateProjectDirectories(
        const EditorProject& project,
        std::string& errorMessage
    )
    {
        errorMessage.clear();

        std::error_code error;

        std::filesystem::create_directories(
            project.GetAssetsDirectory(), error
        );

        if (error)
        {
            errorMessage = "Unable to create Assets directory: "

                + error.message();
            return false;
        }

        const auto modelsDirectory = project.GetAssetsDirectory() / "Models";
        std::filesystem::create_directories(modelsDirectory, error);
        if (error) {
            errorMessage = "Unable to create Assets/Models directory: " + error.message();
            return false;
        }
        std::unique_ptr<const char, void(*)(const char*)> executableDirectory(SDL_GetBasePath(),
            [](const char* path) { SDL_free(const_cast<char*>(path)); });
        std::filesystem::path starterModels = executableDirectory
            ? std::filesystem::path(executableDirectory.get()) / "Assets" / "Models"
            : std::filesystem::current_path() / "Assets" / "Models";
        error.clear();
        if (std::filesystem::is_directory(starterModels, error)) {
            for (std::filesystem::directory_iterator it(starterModels, error), end; !error && it != end; it.increment(error)) {
                if (!it->is_regular_file(error)) { error.clear(); continue; }
                std::filesystem::copy_file(it->path(), modelsDirectory / it->path().filename(),
                    std::filesystem::copy_options::skip_existing, error);
                if (error) {
                    errorMessage = "Unable to copy starter model: " + error.message();
                    return false;
                }
            }
        }

        std::filesystem::create_directories(
            project.GetScenesDirectory(), error
        );

        if (error)
        {
            errorMessage = "Unable to create Scenes directory: "
                + error.message();
            return false;
        }

        std::filesystem::create_directories(
            project.GetSourceDirectory(), error
        );

        if (error)

        {
            errorMessage = "Unable to create Source directory: "
                + error.message();
            return false;
        }

        std::filesystem::create_directories(
            project.GetConfigDirectory(), error
        );

        if (error)
        {
            errorMessage = "Unable to create Config directory: "
                + error.message();
            return false;
        }

        return true;
    }


    void ProjectManager::ReportError(const std::string& message)
    {
        m_Context.AddLog(EditorLogLevel::Error, message);
        m_Context.SetStatusMessage(message);
    }

    void ProjectManager::ReportInfo(const std::string& message)
    {
        m_Context.AddLog(EditorLogLevel::Info, message);
    }
}
