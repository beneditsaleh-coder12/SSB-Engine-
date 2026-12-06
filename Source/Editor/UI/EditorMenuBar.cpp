#include "EditorMenuBar.h"

#include <SSB/UI/Immediate.h>
#include "../Core/EditorContext.h"
#include "../Project/ProjectManager.h"
#include "../Scene/EditorSceneSerializer.h"

#include <SDL3/SDL.h>

#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#endif

#include <array>
#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <utility>

namespace SSB::Editor
{
    namespace
    {
        constexpr float kMenuBarHeight = 36.0f;
        constexpr float kMenuButtonWidth = 78.0f;
        constexpr float kMenuButtonSpacing = 4.0f;
        constexpr float kPopupWidth = 270.0f;
        constexpr float kPopupTop = kMenuBarHeight;
        std::string s_OpenMenu;

        struct SceneDialogResult { std::mutex Mutex; std::string Path; bool Complete = false; };
        SceneDialogResult s_OpenSceneResult;
        SceneDialogResult s_SaveSceneResult;
        const SDL_DialogFileFilter kSceneFilter[]{{"SSB scenes", "*.ssbscene"}, {"All files", "*"}};

        constexpr std::array<const char*, 5> kMenus{
            "File", "Edit", "View", "Window", "Help"
        };

        bool Contains(SSB::UI::Rect bounds, SSB::UI::Vec2 point)
        {
            return point.X >= bounds.X && point.Y >= bounds.Y &&
                point.X <= bounds.X + bounds.W && point.Y <= bounds.Y + bounds.H;
        }

        int MenuIndex(const std::string& menu)
        {
            for (int i = 0; i < static_cast<int>(kMenus.size()); ++i)
                if (menu == kMenus[static_cast<std::size_t>(i)]) return i;
            return 0;
        }

        float PopupHeight(const std::string& menu)
        {
            if (menu == "File") return 340.0f;
            if (menu == "Edit") return 120.0f;
            if (menu == "View") return 540.0f;
            if (menu == "Window") return 145.0f;
            return 100.0f;
        }

        std::string PopupTitle(const std::string& menu)
        {
            return "##SSBMenuPopup-" + menu;
        }

        SSB::UI::Rect PopupBounds(const std::string& menu)
        {
            const float x = 8.0f + MenuIndex(menu) * (kMenuButtonWidth + kMenuButtonSpacing);
            return {x, kPopupTop, kPopupWidth, PopupHeight(menu)};
        }

        void SceneDialogSelected(void* userdata, const char* const* files, int)
        {
            if (!userdata) return;
            auto& result = *static_cast<SceneDialogResult*>(userdata);
            std::lock_guard lock(result.Mutex);
            result.Path = files && files[0] ? files[0] : "";
            result.Complete = true;
        }

        std::string TakeDialogResult(SceneDialogResult& result)
        {
            std::lock_guard lock(result.Mutex);
            if (!result.Complete) return {};
            result.Complete = false;
            return std::exchange(result.Path, {});
        }

        bool SaveScene(SSB::Editor::EditorContext& context, const std::filesystem::path& path)
        {
            if (path.empty()) return false;
            auto scenePath = path;
            if (scenePath.extension().empty()) scenePath.replace_extension(".ssbscene");
            const auto previousPath = context.GetActiveScenePath();
            context.SetActiveScenePath(scenePath);
            const bool saved = context.GetProjectManager().SaveActiveProject();
            if (!saved) context.SetActiveScenePath(previousPath);
            if (saved) context.SetStatusMessage("Scène enregistrée : " + scenePath.filename().string());
            return saved;
        }

        void ProcessSceneDialogs(SSB::Editor::EditorContext& context)
        {
            if (const std::string path = TakeDialogResult(s_OpenSceneResult); !path.empty()) {
                if (context.GetRuntime()) context.StopRuntime();
                SSB::Editor::EditorScene scene;
                std::string error;
                if (SSB::Editor::EditorSceneSerializer::Load(path, scene, context.GetProjectRoot(), error)) {
                    context.GetScene() = std::move(scene);
                    context.SetActiveScenePath(path);
                    context.ClearSelection();
                    context.SetStatusMessage("Scène ouverte : " + std::filesystem::path(path).filename().string());
                } else {
                    context.SetStatusMessage("Ouverture de scène impossible : " + error);
                    context.AddLog(SSB::Editor::EditorLogLevel::Error, "Ouverture de scène impossible : " + error);
                }
            }
            if (const std::string path = TakeDialogResult(s_SaveSceneResult); !path.empty())
                SaveScene(context, path);
        }

        void RequestExit()
        {
            SDL_Event event{};
            event.type = SDL_EVENT_QUIT;
            SDL_PushEvent(&event);
        }

        void OpenDocumentation(const SSB::Editor::EditorContext& context)
        {
            std::unique_ptr<const char, void(*)(const char*)> executable(SDL_GetBasePath(),
                [](const char* path) { SDL_free(const_cast<char*>(path)); });
            std::filesystem::path docs = executable
                ? std::filesystem::path(executable.get()) / "Docs" / "INDEX.md"
                : std::filesystem::current_path() / "Docs" / "INDEX.md";
            if (!std::filesystem::exists(docs)) docs = std::filesystem::current_path() / "Docs" / "INDEX.md";
#ifdef _WIN32
            ShellExecuteW(nullptr, L"open", docs.wstring().c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else
            const std::string url = "file://" + docs.generic_string();
            SDL_OpenURL(url.c_str());
#endif
            (void)context;
        }
    }

    void EditorMenuBar::BeginFrame()
    {
        using namespace SSB::UI::Immediate;
        ClearOverlayInputBlock();
        if (s_OpenMenu.empty()) return;

        if (SSB::UI::Context* context = GetContext())
        {
            const auto& input = context->GetInput();
            const SSB::UI::Vec2 pointer = input.Pointer;
            const bool overMenuBar = pointer.Y >= 0.0f && pointer.Y <= kMenuBarHeight;
            const bool overPopup = Contains(PopupBounds(s_OpenMenu), pointer);
            if (input.PointerPressed && !overMenuBar && !overPopup)
                s_OpenMenu.clear();
        }

        if (!s_OpenMenu.empty())
            SetOverlayInputBlock(PopupBounds(s_OpenMenu), PopupTitle(s_OpenMenu).c_str());
    }

    void EditorMenuBar::Render(const std::function<void(std::string_view)>& openPanel,
        EditorContext& context, const std::function<bool()>& saveLayout,
        const std::function<bool()>& loadLayout)
    {
        using namespace SSB::UI::Immediate;
        ProcessSceneDialogs(context);

        if (BeginMainMenuBar())
        {
            for (const char* menu : kMenus)
            {
                if (Button(menu, {kMenuButtonWidth, 27.0f}))
                    s_OpenMenu = s_OpenMenu == menu ? std::string{} : menu;
                SameLine(0.0f, kMenuButtonSpacing);
            }
            EndMainMenuBar();
        }

        if (s_OpenMenu.empty()) return;

        const std::string menu = s_OpenMenu;
        const std::string popupTitle = PopupTitle(menu);
        const SSB::UI::Rect popup = PopupBounds(menu);
        SetOverlayInputBlock(popup, popupTitle.c_str());
        ActivateWindow(popupTitle.c_str());
        SetNextWindowPos({popup.X, popup.Y});
        SetNextWindowSize({popup.W, popup.H});

        const WindowFlags popupFlags = WindowNoTitleBar | WindowNoResize | WindowNoMove |
            WindowNoSavedSettings | WindowNoScrollbar | WindowNoScrollWithMouse;
        bool closeMenu = false;
        if (Begin(popupTitle.c_str(), nullptr, popupFlags))
        {
            if (menu == "File")
            {
                if (MenuItem("New Project")) { openPanel("Project Launcher"); closeMenu = true; }
                if (MenuItem("Open Project")) { openPanel("Project Launcher"); closeMenu = true; }
                Separator();
                if (MenuItem("New Scene")) {
                    if (context.GetRuntime()) context.StopRuntime();
                    context.CreateDefaultScene();
                    context.SetActiveScenePath({});
                    context.SetStatusMessage("Nouvelle scène créée. Enregistrez-la pour choisir son fichier.");
                    closeMenu = true;
                }
                if (MenuItem("Open Scene...")) {
                    SDL_ShowOpenFileDialog(SceneDialogSelected, &s_OpenSceneResult, SDL_GetKeyboardFocus(),
                        kSceneFilter, 2, context.GetProjectRoot().string().c_str(), false);
                    closeMenu = true;
                }
                if (MenuItem("Save Scene")) {
                    if (context.GetActiveScenePath().empty()) {
                        SDL_ShowSaveFileDialog(SceneDialogSelected, &s_SaveSceneResult, SDL_GetKeyboardFocus(),
                            kSceneFilter, 2, (context.GetProjectRoot() / "Scenes").string().c_str());
                    } else SaveScene(context, context.GetActiveScenePath());
                    closeMenu = true;
                }
                if (MenuItem("Save Scene As...")) {
                    SDL_ShowSaveFileDialog(SceneDialogSelected, &s_SaveSceneResult, SDL_GetKeyboardFocus(),
                        kSceneFilter, 2, (context.GetProjectRoot() / "Scenes").string().c_str());
                    closeMenu = true;
                }
                Separator();
                if (MenuItem("Exit", "Alt+F4")) { RequestExit(); closeMenu = true; }
            }
            else if (menu == "Edit")
            {
                if (MenuItem("Deselect")) { context.ClearSelection(); closeMenu = true; }
                const EntityID selected = context.GetEntitySelection().GetSelectedEntity();
                BeginDisabled(selected == 0);
                if (MenuItem("Delete Selected Object") && selected != 0) {
                    context.GetScene().DestroyEntity(selected);
                    context.ClearSelection();
                    context.SetStatusMessage("Objet supprimé.");
                    closeMenu = true;
                }
                EndDisabled();
            }
            else if (menu == "View")
            {
                constexpr std::array<std::string_view, 14> panels{
                    "Home", "Viewport", "Game", "Hierarchy", "Inspector", "Content Browser",
                    "Scripts", "Console", "Animation", "AI", "Statistics", "Project Settings",
                    "Scene Settings", "Project Launcher"};
                for (const auto panel : panels) {
                    if (MenuItem(std::string(panel).c_str())) { openPanel(panel); closeMenu = true; }
                }
            }
            else if (menu == "Window")
            {
                if (MenuItem("Save Workspace Layout")) {
                    const bool saved = saveLayout && saveLayout();
                    context.SetStatusMessage(saved ? "Disposition enregistrée pour cet utilisateur Windows." : "Impossible d'enregistrer la disposition.");
                    closeMenu = true;
                }
                if (MenuItem("Load Saved Layout")) {
                    const bool loaded = loadLayout && loadLayout();
                    context.SetStatusMessage(loaded ? "Disposition personnelle restaurée." : "Aucune disposition enregistrée ou fichier invalide.");
                    closeMenu = true;
                }
                if (MenuItem("Reset Layout")) {
                    ResetLayout();
                    context.SetStatusMessage("Disposition par défaut restaurée.");
                    closeMenu = true;
                }
            }
            else
            {
                if (MenuItem("Documentation en français")) { OpenDocumentation(context); closeMenu = true; }
                if (MenuItem("About SSB Engine")) {
                    context.SetStatusMessage("SSB Engine — éditeur et runtime 3D.");
                    context.AddLog(EditorLogLevel::Info, "SSB Engine — éditeur et runtime 3D.");
                    closeMenu = true;
                }
            }
            End();
        }

        if (closeMenu)
        {
            s_OpenMenu.clear();
            ClearOverlayInputBlock();
        }
    }
}
