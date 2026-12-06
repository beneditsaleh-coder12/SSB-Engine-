#include "EditorApplication.h"
#include "../Renderer/TextureAssetCache.h"

#include "EditorLayer.h"
#include "../UI/EditorUI.h"
#include "../Project/ProjectManager.h"

#include <glad/gl.h>

#include <SSB/UI/Immediate.h>

#include <SDL3/SDL.h>

#include <iostream>
#include <memory>

namespace SSB::Editor
{
    EditorApplication::EditorApplication(const

        EditorConfig& config)
        : m_Config(config)
    {
    }

    EditorApplication::~EditorApplication()
    {
        Shutdown();
    }

    bool EditorApplication::Initialize()
    {
        if (m_Initialized)
            return true;

        if (!InitializeSDL())
            return false;

        m_Context.GetProjectManager().ReloadRecentProjects();

        if (!InitializeOpenGL())
        {
            ShutdownOpenGL();
            ShutdownSDL();

            return false;
        }

        m_EditorLayer = std::make_unique<EditorLayer>(m_Context);
        m_EditorLayer->OnAttach();

        m_Running = true;
        m_Initialized = true;

        m_Context.AddLog(
            EditorLogLevel::Info,
            "SSB Editor initialized successfully."

        );

        return true;
    }

    bool EditorApplication::InitializeSDL()
    {
        if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
        {
            std::cerr << "SDL initialization failed: "
                << SDL_GetError() << '\n';
            return false;
        }

        return true;
    }

    bool EditorApplication::InitializeOpenGL()
    {
        if (!m_PlatformWindow.Create(
                m_Config.WindowTitle.c_str(),
                m_Config.WindowWidth,
                m_Config.WindowHeight,
                m_Config.Resizable,
                m_Config.StartMaximized,
                m_Config.OpenGLMajorVersion,
                m_Config.OpenGLMinorVersion,
                m_Config.VSync))
        {
            std::cerr << "Native window/OpenGL initialization failed: "
                << SDL_GetError() << '\n';
            return false;
        }

        m_Window = m_PlatformWindow.GetNativeWindow();
        SDL_StartTextInput(m_Window);

        if (!gladLoadGL(
            reinterpret_cast<GLADloadfunc>(SDL_GL_GetProcAddress)))
        {
            std::cerr << "GLAD initialization failed.\n";

            return false;
        }

        glEnable(GL_DEPTH_TEST);

        std::unique_ptr<const char, void(*)(const char*)> basePath(SDL_GetBasePath(),
            [](const char* path) { SDL_free(const_cast<char*>(path)); });
        std::string fontPath = basePath ? basePath.get() : "";
        fontPath += "Assets/Fonts/Roboto-Medium.ttf";
        if (!m_SSBUIRenderer.Initialize(fontPath.c_str())) {
            std::cerr << "SSB UI OpenGL renderer initialization failed.\\n";
            return false;
        }

        return true;
    }

    void EditorApplication::Run()
    {
        if (!m_Initialized || !m_Running)
            return;

        Uint64 previousTime = SDL_GetPerformanceCounter();

        while (m_Running)
        {
            const Uint64 currentTime = SDL_GetPerformanceCounter();

            const double frequency =
                static_cast<double>(SDL_GetPerformanceFrequency());

            const float deltaTime =

                static_cast<float>(
                    static_cast<double>(currentTime - previousTime) / frequency
                    );

            m_FrameDeltaTime=deltaTime;

            previousTime = currentTime;

            if (Engine* runtime = m_Context.GetRuntime())
                runtime->BeginInputFrame();

            ProcessEvents();
            Update(deltaTime);
            Render();
        }
    }

    void EditorApplication::ProcessEvents()
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            switch(event.type) {
            case SDL_EVENT_MOUSE_MOTION:
                m_SSBUIInput.Pointer={event.motion.x*m_UIScaleX,event.motion.y*m_UIScaleY};
                m_SSBUIInput.PointerDelta={event.motion.xrel*m_UIScaleX,event.motion.yrel*m_UIScaleY};
                break;
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                m_SSBUIInput.Pointer={event.button.x*m_UIScaleX,event.button.y*m_UIScaleY};
                if(event.button.button==SDL_BUTTON_LEFT){m_SSBUIInput.PointerPressed=true;m_SSBUIInput.PointerDown=true;}
                if(event.button.button==SDL_BUTTON_RIGHT){m_SSBUIInput.RightPointerPressed=true;m_SSBUIInput.RightPointerDown=true;}
                break;
            case SDL_EVENT_MOUSE_BUTTON_UP:
                m_SSBUIInput.Pointer={event.button.x*m_UIScaleX,event.button.y*m_UIScaleY};
                if(event.button.button==SDL_BUTTON_LEFT){m_SSBUIInput.PointerDown=false;m_SSBUIInput.PointerReleased=true;}
                if(event.button.button==SDL_BUTTON_RIGHT){m_SSBUIInput.RightPointerDown=false;m_SSBUIInput.RightPointerReleased=true;}
                break;
            case SDL_EVENT_MOUSE_WHEEL:
                m_SSBUIInput.Wheel=event.wheel.y;
                break;
            case SDL_EVENT_TEXT_INPUT:
                if(event.text.text)m_SSBUIInput.TextInput+=event.text.text;
                break;
            case SDL_EVENT_KEY_DOWN:
                if(event.key.key==SDLK_BACKSPACE)m_SSBUIInput.BackspacePressed=true;
                if(event.key.key==SDLK_RETURN||event.key.key==SDLK_KP_ENTER)m_SSBUIInput.EnterPressed=true;
                if(event.key.key>=0&&event.key.key<static_cast<SDL_Keycode>(m_SSBUIInput.KeysDown.size())){m_SSBUIInput.KeysDown[static_cast<std::size_t>(event.key.key)]=true;m_SSBUIInput.KeysPressed[static_cast<std::size_t>(event.key.key)]=true;}
                break;
            case SDL_EVENT_KEY_UP:
                if(event.key.key>=0&&event.key.key<static_cast<SDL_Keycode>(m_SSBUIInput.KeysDown.size()))m_SSBUIInput.KeysDown[static_cast<std::size_t>(event.key.key)]=false;
                break;
            case SDL_EVENT_WINDOW_FOCUS_GAINED:
                m_SSBUIInput.WindowFocused=true;
                break;
            case SDL_EVENT_WINDOW_FOCUS_LOST:
                m_SSBUIInput.WindowFocused=false;
                break;
            default:break;
            }

            if (Engine* runtime = m_Context.GetRuntime())
                runtime->HandleEvent(event);


            if (event.type == SDL_EVENT_QUIT)
                m_Running = false;

            if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED &&
                event.window.windowID == SDL_GetWindowID(m_Window))
            {
                m_Running = false;
            }
        }
    }

    void EditorApplication::Update(float deltaTime)
    {
        if (m_EditorLayer)
            m_EditorLayer->OnUpdate(deltaTime);

    }

    void EditorApplication::Render()
    {
        std::string title = "SSB Editor - Project Launcher";
        if (const EditorProject* project = m_Context.GetProjectManager().GetActiveProject())
            title = project->GetName() + " - SSB Editor";
        if (title != m_LastWindowTitle)
        {
            m_PlatformWindow.SetTitle(title.c_str());
            m_LastWindowTitle = std::move(title);
        }

        int width=0,height=0,logicalWidth=0,logicalHeight=0;
        SDL_GetWindowSizeInPixels(m_Window,&width,&height);
        SDL_GetWindowSize(m_Window,&logicalWidth,&logicalHeight);
        m_UIScaleX=logicalWidth>0?static_cast<float>(width)/logicalWidth:1.0f;
        m_UIScaleY=logicalHeight>0?static_cast<float>(height)/logicalHeight:1.0f;
        m_SSBUI.BeginFrame(static_cast<float>(width),static_cast<float>(height),m_SSBUIInput);
        SSB::UI::Immediate::SetContext(&m_SSBUI);
        m_SSBUIInput.DeltaTime=m_FrameDeltaTime;
        SSB::UI::Immediate::NewFrame(m_FrameDeltaTime);
        m_SSBUIInput.PointerPressed=false;
        m_SSBUIInput.PointerReleased=false;
        m_SSBUIInput.RightPointerPressed=false;
        m_SSBUIInput.RightPointerReleased=false;
        m_SSBUIInput.PointerDelta={};
        m_SSBUIInput.Wheel=0.0f;
        m_SSBUIInput.KeysPressed.fill(false);
        m_SSBUIInput.BackspacePressed=false;
        m_SSBUIInput.EnterPressed=false;
        m_SSBUIInput.TextInput.clear();

        if (m_EditorLayer)
            m_EditorLayer->OnUIRender(m_SSBUI);

        SSB::UI::Immediate::Render();

        m_SSBUI.EndFrame();

        glViewport(0, 0, width, height);


        glClearColor(0.10f, 0.105f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        m_SSBUIRenderer.Render(m_SSBUI.GetDrawList(),width,height);

        m_PlatformWindow.SwapBuffers();
    }

    void EditorApplication::Shutdown()
    {
        if (!m_Initialized && !m_PlatformWindow.IsOpen())
            return;

        m_Running = false;

        if (m_Context.GetRuntime())
            m_Context.StopRuntime();
        if (m_Context.GetProjectManager().HasActiveProject())
            m_Context.GetProjectManager().SaveActiveProject();

        if (m_EditorLayer)

        {
            m_EditorLayer->OnDetach();
            m_EditorLayer.reset();
        }

        EditorUI::Shutdown();

        // GPU resources must be released while the OpenGL context is still current.
        TextureAssetCache::Clear();

        ShutdownOpenGL();
        ShutdownSDL();

        m_Initialized = false;
    }

    void EditorApplication::ShutdownOpenGL()
    {
        m_SSBUIRenderer.Shutdown();
        if (m_Window)
            SDL_StopTextInput(m_Window);
        m_PlatformWindow.Destroy();
        m_Window = nullptr;
    }

    void EditorApplication::ShutdownSDL()
    {
        SDL_Quit();
    }

    bool EditorApplication::IsRunning() const noexcept
    {
        return m_Running;
    }

    SDL_Window* EditorApplication::GetWindow() const noexcept
    {
        return m_Window;
    }

    EditorContext& EditorApplication::GetContext() noexcept
    {
        return m_Context;
    }


    const EditorConfig& EditorApplication::GetConfig() const noexcept
    {
        return m_Config;
    }
}
