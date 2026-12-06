#include "ProjectLauncherPanel.h"

#include "../Core/EditorContext.h"
#include "../Project/ProjectManager.h"

#include <SSB/UI/Immediate.h>
#include <SDL3/SDL.h>

#include <algorithm>
#include <filesystem>

namespace SSB::Editor {

ProjectLauncherPanel::ProjectLauncherPanel() {
    m_IsOpen = false;
}

void ProjectLauncherPanel::FolderSelected(void* userdata, const char* const* files, int) {
    if (!userdata || !files || !files[0]) return;
    auto& result = *static_cast<DialogResult*>(userdata);
    std::lock_guard lock(result.Mutex);
    result.Path = files[0];
}

void ProjectLauncherPanel::ProjectSelected(void* userdata, const char* const* files, int) {
    if (!userdata || !files || !files[0]) return;
    auto& result = *static_cast<DialogResult*>(userdata);
    std::lock_guard lock(result.Mutex);
    result.Path = files[0];
}

void ProjectLauncherPanel::QueueProjectOpen(std::filesystem::path projectFile) {
    m_LoadingProject = std::move(projectFile);
    m_LoadingError.clear();
    m_LoadingFrame = 0;
    m_Loading = true;
    m_CompleteAfterLoading = false;
    m_OpenStarted = false;
    m_IsOpen = true;
}

void ProjectLauncherPanel::RenderLoading(EditorContext& context) {
    using namespace SSB::UI::Immediate;
    const Viewport* viewport = GetMainViewport();
    SetNextWindowPos({viewport->WorkPos.x + viewport->WorkSize.x * 0.5f,
        viewport->WorkPos.y + viewport->WorkSize.y * 0.5f}, Condition::Always, {0.5f, 0.5f});
    SetNextWindowSize({std::min(980.0f, viewport->WorkSize.x - 56.0f),
        std::min(650.0f, viewport->WorkSize.y - 56.0f)}, Condition::Always);
    const auto flags = WindowNoDocking | WindowNoMove | WindowNoResize | WindowNoCollapse | WindowNoSavedSettings;
    if (!Begin("Loading Project", nullptr, flags)) { End(); return; }

    const float progress = m_CompleteAfterLoading
        ? std::min(static_cast<float>(m_LoadingFrame) / 18.0f, 1.0f)
        : context.GetProjectManager().GetOpenProgress();
    const unsigned stage = progress < 0.20f ? 0u : progress < 0.42f ? 1u :
        progress < 0.80f ? 2u : progress < 0.96f ? 3u : 4u;
    static constexpr const char* steps[] = {
        "Checking project files", "Reading project settings", "Loading the startup scene",
        "Preparing project assets and editor systems", "Opening the workspace"
    };
    Dummy({0.0f, 42.0f});
    SetWindowFontScale(2.0f);
    TextColored({0.34f, 0.70f, 1.0f, 1.0f}, "SSB ENGINE");
    SetWindowFontScale(1.0f);
    Separator();
    TextWrapped("Starting %s", m_LoadingProject.stem().string().c_str());
    TextDisabled("%s", steps[stage]);

    const Float2 available = GetContentRegionAvail();
    const float barWidth = std::max(240.0f, available.x);
    Dummy({barWidth, 16.0f});
    if (SSB::UI::DrawList* draw = GetWindowDrawList()) {
        const Float2 barMin = GetItemRectMin();
        const Float2 barMax = GetItemRectMax();
        draw->AddRectFilled(barMin, barMax, std::uint32_t{0xff292d34});
        draw->AddRectFilled(barMin, {barMin.x + (barMax.x - barMin.x) * progress, barMax.y},
            std::uint32_t{0xffca7738});
    }
    if (!m_LoadingError.empty()) {
        TextColored({1.0f, 0.34f, 0.30f, 1.0f}, "%s", m_LoadingError.c_str());
        if (Button("Back to project manager", {240.0f, 40.0f})) {
            m_Loading = false;
            m_LoadingProject.clear();
            m_IsOpen = false;
        }
    } else if (m_CompleteAfterLoading) {
        if (++m_LoadingFrame >= 18u) {
            context.SetStatusMessage("Editor workspace ready.");
            m_CompleteAfterLoading = false;
            m_Loading = false;
            m_LoadingProject.clear();
            m_IsOpen = false;
        }
    } else if (!m_OpenStarted) {
        m_OpenStarted = true;
        if (!context.GetProjectManager().BeginOpenProject(m_LoadingProject))
            m_LoadingError = std::string(context.GetStatusMessage());
    } else {
        const auto state = context.GetProjectManager().PollOpenProject();
        if (state == ProjectManager::OpenState::Succeeded) {
            context.AddLog(EditorLogLevel::Info, "Project startup complete; editor workspace ready.");
            m_Loading = false;
            m_LoadingProject.clear();
            m_IsOpen = false;
        } else if (state == ProjectManager::OpenState::Failed) {
            m_LoadingError = context.GetProjectManager().GetOpenError();
        }
    }
    End();
}

void ProjectLauncherPanel::OnSSBUIRender(EditorContext& context) {
    if (m_Loading) {
        RenderLoading(context);
        return;
    }
    if (!m_IsOpen && context.GetProjectManager().HasActiveProject())
        return;

    {
        std::lock_guard lock(m_FolderResult.Mutex);
        if (!m_FolderResult.Path.empty()) {
            m_SelectedParent = m_FolderResult.Path;
            m_FolderResult.Path.clear();
        }
    }
    {
        std::lock_guard lock(m_ProjectResult.Mutex);
        if (!m_ProjectResult.Path.empty()) {
            QueueProjectOpen(m_ProjectResult.Path);
            m_ProjectResult.Path.clear();
        }
    }
    if (m_Loading) {
        RenderLoading(context);
        return;
    }

    using namespace SSB::UI::Immediate;
    const Viewport* viewport = GetMainViewport();
    SetNextWindowPos({viewport->WorkPos.x + viewport->WorkSize.x * 0.5f,
        viewport->WorkPos.y + viewport->WorkSize.y * 0.5f}, Condition::FirstUseEver, {0.5f, 0.5f});
    SetNextWindowSize({std::max(680.0f, viewport->WorkSize.x * 0.88f),
        std::max(500.0f, viewport->WorkSize.y * 0.86f)}, Condition::FirstUseEver);
    const auto flags = WindowNoDocking | WindowNoMove | WindowNoResize | WindowNoCollapse | WindowNoSavedSettings;
    if (!Begin("Project Manager", &m_IsOpen, flags)) { End(); return; }

    Dummy({0.0f, 12.0f});
    SetWindowFontScale(1.9f);
    TextColored({0.34f, 0.70f, 1.0f, 1.0f}, "SSB ENGINE");
    SetWindowFontScale(1.0f);
    TextWrapped("Create a project or continue from one of your recent projects.");
    Separator();
    BeginTabBar("ProjectStartTabs");
    if (BeginTabItem("Recent Projects")) {
        Spacing();
        const auto& recent = context.GetProjectManager().GetRecentProjects();
        if (recent.empty()) {
            TextDisabled("Your opened projects will appear here.");
        } else {
            constexpr std::size_t pageSize = 6;
            const std::size_t pageCount = (recent.size() + pageSize - 1) / pageSize;
            m_RecentPage = std::min(m_RecentPage, pageCount - 1);
            if (Button("Previous", {110.0f, 30.0f}))
                m_RecentPage = m_RecentPage == 0 ? pageCount - 1 : m_RecentPage - 1;
            SameLine();
            Text("Page %zu / %zu", m_RecentPage + 1, pageCount);
            SameLine();
            if (Button("Next", {110.0f, 30.0f}))
                m_RecentPage = (m_RecentPage + 1) % pageCount;
            const std::size_t begin = m_RecentPage * pageSize;
            const std::size_t end = std::min(begin + pageSize, recent.size());
            for (std::size_t i = begin; i < end; ++i) {
                const auto& project = recent[i];
                const std::string label = project.stem().string() + "    •    " + project.parent_path().string();
                if (Button(label.c_str(), {-1.0f, 48.0f}))
                    QueueProjectOpen(project);
            }
        }
        Spacing();
        if (Button("Browse for an existing project…", {-1.0f, 44.0f}))
            SDL_ShowOpenFileDialog(ProjectSelected, &m_ProjectResult, SDL_GetKeyboardFocus(),
                &m_ProjectFilter, 1, nullptr, false);
        EndTabItem();
    }
    if (BeginTabItem("Create Project")) {
        Spacing();
        SetNextItemWidth(std::max(420.0f, GetContentRegionAvail().x));
        InputText("Project name", m_ProjectName.data(), m_ProjectName.size());
        if (Button("Choose parent folder…", {260.0f, 38.0f})) {
            const std::string initial = m_SelectedParent.empty()
                ? std::filesystem::current_path().string() : m_SelectedParent.string();
            SDL_ShowOpenFolderDialog(FolderSelected, &m_FolderResult, SDL_GetKeyboardFocus(),
                initial.c_str(), false);
        }
        TextWrapped("Parent folder: %s", m_SelectedParent.empty()
            ? "Select a folder" : m_SelectedParent.string().c_str());
        TextDisabled("A folder named after your project will be created inside this location.");
        Spacing();
        if (Button("Create Project and Open Editor", {-1.0f, 48.0f})) {
            const auto parent = m_SelectedParent.empty()
                ? std::filesystem::current_path() : m_SelectedParent;
            if (context.GetProjectManager().CreateProject(parent, m_ProjectName.data())) {
                const auto* project = context.GetProjectManager().GetActiveProject();
                if (project) {
                    m_LoadingProject = project->GetProjectFilePath();
                    m_LoadingFrame = 0u;
                    m_Loading = true;
                    m_CompleteAfterLoading = true;
                    m_OpenStarted = false;
                    m_IsOpen = true;
                }
            }
        }
        EndTabItem();
    }
    EndTabBar();
    if (!context.GetStatusMessage().empty()) {
        Separator();
        TextWrapped("%.*s", static_cast<int>(context.GetStatusMessage().size()),
            context.GetStatusMessage().data());
    }
    End();
    if (m_Loading)
        RenderLoading(context);
}

}
