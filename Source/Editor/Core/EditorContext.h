#pragma once

#include "../Services/EditorServiceRegistry.h"
#include "../Services/EditorNotificationService.h"
#include "../Debug/EditorDebugSettings.h"
#include "../Debug/EditorDebugStats.h"
#include "../Scene/EditorScene.h"
#include "../Scene/EnttitySelection.h"
#include"../../Runtime/Engine/Include/SSB/Engine/Engine.h"
#include "../Scene/EditorSceneSync.h"

#include <filesystem>
#include <string>
#include <string_view>
#include <vector>
#include<memory>
#include<unordered_map>

namespace SSB::Editor
{
    class ProjectManager;
    enum class EditorPlayState
    {

        Edit,
        Playing,
        Paused
    };

    enum class EditorLogLevel
    {
        Info,
        Warning,
        Error
    };

    struct EditorLogEntry
    {
        EditorLogLevel Level = EditorLogLevel::Info;
        std::string Message;
    };

    class EditorContext
    {

    public:
        EditorContext();
        ~EditorContext();

        EditorContext(const EditorContext&) = delete;
        EditorContext& operator=(const EditorContext&) = delete;

        void SetProjectRoot(std::filesystem::path path);
        [[nodiscard]]
        const std::filesystem::path& GetProjectRoot() const noexcept;

        void SetActiveScenePath(std::filesystem::path path);
        [[nodiscard]] const std::filesystem::path& GetActiveScenePath() const noexcept;

        void SetSelectedPath(std::filesystem::path path);
        [[nodiscard]]
        const std::filesystem::path& GetSelectedPath() const noexcept;

        void ClearSelection();

        void AddLog(EditorLogLevel level, std::string message);
        [[nodiscard]]
        const std::vector<EditorLogEntry>& GetLogs() const noexcept;
        void ClearLogs();

        void SetPlayState(EditorPlayState state) noexcept;
        [[nodiscard]]
        EditorPlayState GetPlayState() const noexcept;
        [[nodiscard]]
        bool IsPlaying() const noexcept;

        void SetStatusMessage(std::string message);
        [[nodiscard]]
        std::string_view GetStatusMessage()

            const noexcept;

        [[nodiscard]]
        EditorServiceRegistry& GetServiceRegistry() noexcept;
        [[nodiscard]]
        EditorNotificationService& GetNotificationService() noexcept;

        [[nodiscard]]
        EditorDebugSettings& GetDebugSettings() noexcept;
        [[nodiscard]]
        const EditorDebugSettings& GetDebugSettings() const noexcept;

        [[nodiscard]]
        EditorDebugStats& GetDebugStats() noexcept;
        [[nodiscard]]
        const EditorDebugStats& GetDebugStats() const noexcept;

        [[nodiscard]]
        EditorScene& GetScene() noexcept;
        [[nodiscard]]
        const EditorScene& GetScene() const noexcept;

        [[nodiscard]]
        EntitySelection& GetEntitySelection() noexcept;
        [[nodiscard]]
        const EntitySelection& GetEntitySelection() const noexcept;

        [[nodiscard]] ProjectManager& GetProjectManager() noexcept;
        [[nodiscard]] const ProjectManager& GetProjectManager() const noexcept;
        void CreateDefaultScene();

        bool StartRuntime();
        void StopRuntime();
        void TickRuntime(float deltaTime);

        [[nodiscard]] Engine* GetRuntime() noexcept;
        [[nodiscard]] const Engine* GetRuntime() const noexcept;

        bool SynchronizeRuntimeScene();

    private:
        bool SynchronizeRuntimePhysics();




        std::filesystem::path m_ProjectRoot;
        std::filesystem::path m_ActiveScenePath;
        std::filesystem::path m_SelectedPath;

        std::vector<EditorLogEntry> m_Logs;

        EditorPlayState m_PlayState = EditorPlayState::Edit;
        std::string m_StatusMessage = "Ready";

        EditorServiceRegistry m_ServiceRegistry;
        EditorNotificationService m_NotificationService;

        EditorDebugSettings m_DebugSettings;
        EditorDebugStats m_DebugStats;

        EditorScene m_Scene;
        EntitySelection m_EntitySelection;
        std::unique_ptr<ProjectManager> m_ProjectManager;

        std::unique_ptr<Engine> m_Runtime;

        RuntimeEntityMap m_RuntimeEntityIDs;
    };
}

