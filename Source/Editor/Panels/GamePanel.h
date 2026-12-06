#pragma once

#include "EditorPanel.h"
#include "../Renderer/EditorFramebuffer.h"
#include "../Renderer/EditorCamera.h"
#include "../Renderer/ViewportRenderer.h"

namespace SSB::Editor
{
    class GamePanel final : public EditorPanel
    {
    public:
        GamePanel() = default;
        ~GamePanel() override;

        GamePanel(const GamePanel&) = delete;
        GamePanel& operator=(const GamePanel&) = delete;


        void OnSSBUIRender(EditorContext& context) override;

        [[nodiscard]]
        std::string_view GetName() const noexcept override
        {
            return "Game";
        }

    private:
        void LoadSplashTexture();
        EditorFramebuffer m_Framebuffer;
        EditorCamera m_Camera;
        ViewportRenderer m_Renderer;
        unsigned int m_SplashTexture = 0;
        bool m_SplashLoadAttempted = false;
        int m_SplashWidth = 0;
        int m_SplashHeight = 0;
    };
}

