#include "EditorUI.h"

#include "EditorStyle.h"
#include "EditorMenuBar.h"
#include "EditorToolbar.h"
#include "EditorDockspace.h"
#include "EditorStatusBar.h"

#include "../Core/EditorContext.h"

#include "../Panels/EditorPanel.h"
#include "../Panels/ViewportPanel.h"
#include "../Panels/HierarchyPanel.h"
#include "../Panels/InspectorPanel.h"
#include "../Panels/ContentBrowerPanel.h"
#include "../Panels/ConsolePanel.h"

#include "../Panels/StatisticsPanel.h"
#include "../Panels/ProjectSettingsPanel.h"
#include "../Panels/SceneSettingsPanel.h"
#include "../Panels/GamePanel.h"
#include "../Panels/AnimationPanel.h"
#include "../Panels/HomePanel.h"
#include "../Panels/AIPanel.h"
#include "../Panels/ProjectLauncherPanel.h"
#include "../Panels/ScriptsPanel.h"
#include "../Project/ProjectManager.h"

#include <SSB/UI/SSBUI.h>
#include <SSB/UI/Immediate.h>
#include <SDL3/SDL.h>

#include <memory>
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>

namespace SSB::Editor
{
    bool EditorUI::s_Initialized = false;

    std::vector<std::unique_ptr<EditorPanel>> EditorUI::s_Panels;

    namespace {
        bool s_LayoutLoaded = false;
        std::string s_LastSavedLayout;
        float s_LayoutSaveDelay = 0.0f;

        std::filesystem::path LayoutFilePath()
        {
            std::unique_ptr<const char, void(*)(const char*)> preferences(
                SDL_GetPrefPath("SSB", "SSB Engine"),
                [](const char* path) { SDL_free(const_cast<char*>(path)); });
            if (!preferences) return {};
            return std::filesystem::u8path(preferences.get()) / "editor-layout-v1.ssbui";
        }
    }

    void EditorUI::Initialize()
    {
        if (s_Initialized)
            return;

        EditorStyle::Apply();

        s_Panels.clear();

        s_Panels.push_back(std::make_unique<ProjectLauncherPanel>());
        s_Panels.push_back(std::make_unique<HomePanel>());
        s_Panels.push_back(std::make_unique<AIPanel>());
        s_Panels.push_back(std::make_unique<ScriptsPanel>());

        s_Panels.push_back(
            std::make_unique<ViewportPanel>()
        );
        s_Panels.push_back(std::make_unique<GamePanel>());
        s_Panels.push_back(std::make_unique<AnimationPanel>());

        s_Panels.push_back(
            std::make_unique<HierarchyPanel>()
        );

        s_Panels.push_back(
            std::make_unique<InspectorPanel>()
        );

        s_Panels.push_back(
            std::make_unique<ContentBrowserPanel>()
        );

        s_Panels.push_back(
            std::make_unique<ConsolePanel>()
        );

        s_Panels.push_back(
            std::make_unique<StatisticsPanel>()
        );

        s_Panels.push_back(
            std::make_unique<ProjectSettingsPanel>()
        );

        s_Panels.push_back(
            std::make_unique<SceneSettingsPanel>()
        );

        for(auto& panel:s_Panels){
            const auto name=panel->GetName();
            if(name=="Home"||name=="AI"||name=="Animation"||name=="Scripts"||
               name=="Statistics"||name=="Project Settings"||name=="Scene Settings")
                panel->SetOpen(false);
        }

        s_LayoutLoaded = false;
        s_LastSavedLayout.clear();
        s_LayoutSaveDelay = 0.0f;
        s_Initialized = true;
    }

    void EditorUI::Shutdown()
    {
        if (s_Initialized) (void)SaveLayout();
        s_Panels.clear();
        s_Initialized = false;
        s_LayoutLoaded = false;
        s_LastSavedLayout.clear();
    }

    void EditorUI::Render(EditorContext& context, SSB::UI::Context& ui)
    {
        if (!s_Initialized)
            Initialize();

        ProjectLauncherPanel* launcher=nullptr;
        for(const auto& panel:s_Panels)if(panel->GetName()=="Project Launcher"){launcher=static_cast<ProjectLauncherPanel*>(panel.get());break;}
        if(!context.GetProjectManager().HasActiveProject() || (launcher&&launcher->IsOpen())) {
            if(!context.GetProjectManager().HasActiveProject()&&launcher)launcher->SetOpen(true);
            ui.SetWidgetRoot(nullptr);
            if(launcher)launcher->OnSSBUIRender(context);
            return;
        }

        ui.SetWidgetRoot(nullptr);

        const auto openPanel=[&context](std::string_view name){
            for(auto& panel:s_Panels)if(panel->GetName()==name){
                panel->SetOpen(true);
                SSB::UI::Immediate::ActivateWindow(panel->GetName().data());
                break;
            }
        };
        EditorMenuBar::BeginFrame();

        for (auto& panel : s_Panels)
            if (panel->GetName() != "Project Launcher")
                SSB::UI::Immediate::RegisterDockWindow(panel->GetName().data(), panel->GetOpenState());

        if (!s_LayoutLoaded) {
            if (!LoadLayout()) SSB::UI::Immediate::ResetLayout();
            s_LayoutLoaded = true;
        }

        EditorDockspace::Render();

        EditorToolbar::Render(context);

        std::vector<EditorPanel*> orderedPanels;
        orderedPanels.reserve(s_Panels.size());
        for (const auto& panel : s_Panels)
            orderedPanels.push_back(panel.get());
        std::stable_sort(orderedPanels.begin(), orderedPanels.end(), [](const EditorPanel* a, const EditorPanel* b) {
            return SSB::UI::Immediate::GetWindowOrder(a->GetName()) <
                SSB::UI::Immediate::GetWindowOrder(b->GetName());
        });
        for (EditorPanel* panel : orderedPanels)
            panel->OnSSBUIRender(context);

        EditorStatusBar::Render(context);
        EditorMenuBar::Render(openPanel, context, &EditorUI::SaveLayout, &EditorUI::LoadLayout);

        const std::string currentLayout = SSB::UI::Immediate::SerializeLayout();
        if (s_LastSavedLayout.empty()) s_LastSavedLayout = currentLayout;
        else if (currentLayout != s_LastSavedLayout) {
            s_LayoutSaveDelay += std::max(0.0f, SSB::UI::Immediate::GetIO().DeltaTime);
            if (s_LayoutSaveDelay >= 0.75f) (void)SaveLayout();
        } else s_LayoutSaveDelay = 0.0f;
    }

    bool EditorUI::SaveLayout()
    {
        if (!s_LayoutLoaded) return false;
        const auto path = LayoutFilePath();
        if (path.empty()) return false;
        std::error_code error;
        std::filesystem::create_directories(path.parent_path(), error);
        if (error) return false;
        const auto temporary = path.string() + ".tmp";
        {
            std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
            if (!output) return false;
            const std::string layout = SSB::UI::Immediate::SerializeLayout();
            output.write(layout.data(), static_cast<std::streamsize>(layout.size()));
            output.flush();
            if (!output) return false;
        }
        std::filesystem::rename(temporary, path, error);
        if (error) {
            error.clear();
            std::filesystem::remove(path, error);
            error.clear();
            std::filesystem::rename(temporary, path, error);
        }
        if (error) { std::filesystem::remove(temporary, error); return false; }
        s_LastSavedLayout = SSB::UI::Immediate::SerializeLayout();
        s_LayoutSaveDelay = 0.0f;
        return true;
    }

    bool EditorUI::LoadLayout()
    {
        const auto path = LayoutFilePath();
        if (path.empty()) return false;
        std::ifstream input(path, std::ios::binary);
        if (!input) return false;
        const std::string layout((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
        if (!SSB::UI::Immediate::DeserializeLayout(layout)) return false;
        s_LastSavedLayout = SSB::UI::Immediate::SerializeLayout();
        s_LayoutSaveDelay = 0.0f;
        return true;
    }
}

