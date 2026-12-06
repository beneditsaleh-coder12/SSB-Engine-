#pragma once

#include "EditorConfig.h"
#include "EditorContext.h"

#include <SDL3/SDL.h>
#include <SSB/UI/SSBUI.h>
#include <SSB/Window/Window.h>

#include <memory>
#include <string>

namespace SSB::Editor
{
    class EditorLayer;

    class EditorApplication
    {
    public:
        explicit EditorApplication(const EditorConfig& config = {});

        ~EditorApplication();

        EditorApplication(const EditorApplication&) = delete;
        EditorApplication& operator=(const EditorApplication&) = delete;

        bool Initialize();
        void Run();
        void Shutdown();

        [[nodiscard]]
        bool IsRunning() const noexcept;

        [[nodiscard]]
        SDL_Window* GetWindow() const noexcept;

        [[nodiscard]]
        EditorContext& GetContext() noexcept;

        [[nodiscard]]
        const EditorConfig& GetConfig() const noexcept;

    private:
        bool InitializeSDL();
        bool InitializeOpenGL();

        void ProcessEvents();
        void Update(float deltaTime);
        void Render();

        void ShutdownOpenGL();
        void ShutdownSDL();

    private:
        EditorConfig m_Config;
        EditorContext m_Context;

        SDL_Window* m_Window = nullptr;
        Window m_PlatformWindow;

        std::unique_ptr<EditorLayer> m_EditorLayer;

        bool m_Running = false;
        bool m_Initialized = false;
        std::string m_LastWindowTitle;
        SSB::UI::Context m_SSBUI;
        SSB::UI::OpenGLRenderer m_SSBUIRenderer;
        SSB::UI::InputFrame m_SSBUIInput{};
        float m_UIScaleX = 1.0f;
        float m_UIScaleY = 1.0f;
        float m_FrameDeltaTime = 1.0f / 60.0f;
    };
}
