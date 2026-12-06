#pragma once

#include "EditorPanel.h"

#include <SDL3/SDL_dialog.h>

#include <array>
#include <filesystem>
#include <mutex>
#include <string>

namespace SSB::Editor {

class ProjectLauncherPanel final : public EditorPanel {
public:
    ProjectLauncherPanel();
    void OnSSBUIRender(EditorContext& context) override;

    [[nodiscard]] std::string_view GetName() const noexcept override { return "Project Launcher"; }
    [[nodiscard]] bool IsLoading() const noexcept { return m_Loading; }

private:
    struct DialogResult { std::mutex Mutex; std::string Path; };
    static void FolderSelected(void* userdata, const char* const* files, int filter);
    static void ProjectSelected(void* userdata, const char* const* files, int filter);

    void QueueProjectOpen(std::filesystem::path projectFile);
    void RenderLoading(EditorContext& context);

    DialogResult m_FolderResult{};
    DialogResult m_ProjectResult{};
    std::filesystem::path m_SelectedParent;
    std::filesystem::path m_SelectedProject;
    std::filesystem::path m_LoadingProject;
    std::string m_LoadingError;
    std::array<char, 128> m_ProjectName{'M', 'y', 'G', 'a', 'm', 'e', '\0'};
    SDL_DialogFileFilter m_ProjectFilter{"SSB Project", "*.ssbproject"};
    bool m_Loading = false;
    bool m_CompleteAfterLoading = false;
    bool m_OpenStarted = false;
    unsigned m_LoadingFrame = 0;
    std::size_t m_RecentPage = 0;
};

}
