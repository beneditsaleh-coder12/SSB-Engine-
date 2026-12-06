#include "GamePanel.h"
#include "../Core/EditorContext.h"


#include <glad/gl.h>
#include <SSB/UI/Immediate.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <memory>

namespace SSB::Editor
{
    GamePanel::~GamePanel()
    {
        m_Renderer.Shutdown();
        if (m_SplashTexture != 0) glDeleteTextures(1, &m_SplashTexture);
    }

    void GamePanel::LoadSplashTexture()
    {
        if (m_SplashLoadAttempted) return;
        m_SplashLoadAttempted = true;
        std::unique_ptr<const char, void(*)(const char*)> basePath(SDL_GetBasePath(),
            [](const char* path) { SDL_free(const_cast<char*>(path)); });
        const std::string path = std::string(basePath ? basePath.get() : "") + "Assets/SSBEngine.png";
        SDL_Surface* source = IMG_Load(path.c_str());
        if (!source) return;
        SDL_Surface* rgba = SDL_ConvertSurface(source, SDL_PIXELFORMAT_RGBA32);
        SDL_DestroySurface(source);
        if (!rgba) return;
        if (!SDL_LockSurface(rgba)) { SDL_DestroySurface(rgba); return; }
        glGenTextures(1, &m_SplashTexture);
        glBindTexture(GL_TEXTURE_2D, m_SplashTexture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        GLint oldAlignment = 4;
        glGetIntegerv(GL_UNPACK_ALIGNMENT, &oldAlignment);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, rgba->w, rgba->h, 0,
            GL_RGBA, GL_UNSIGNED_BYTE, rgba->pixels);
        glPixelStorei(GL_UNPACK_ALIGNMENT, oldAlignment);
        glBindTexture(GL_TEXTURE_2D, 0);
        SDL_UnlockSurface(rgba);
        m_SplashWidth = rgba->w;
        m_SplashHeight = rgba->h;
        SDL_DestroySurface(rgba);
    }

    namespace
    {

        Mat4 MultiplyMatrices(const Mat4& a, const Mat4& b)
        {
            Mat4 result{};

            for (int column = 0; column < 4; ++column)
            {
                for (int row = 0; row < 4; ++row)
                {
                    for (int k = 0; k < 4; ++k)
                    {
                        result.elements[column * 4 + row] +=
                            a.elements[k * 4 + row] *
                            b.elements[column * 4 + k];
                    }
                }
            }

            return result;

        }

        bool InvertMatrix(const Mat4& matrix, Mat4& result)
        {
            float augmented[4][8]{};

            for (int row = 0; row < 4; ++row)
            {
                for (int column = 0; column < 4; ++column)
                {
                    augmented[row][column] =
                        matrix.elements[column * 4 + row];
                }

                augmented[row][row + 4] = 1.0f;
            }

            for (int column = 0; column < 4; ++column)
            {
                int pivot = column;

                for (int row = column + 1; row < 4; ++row)
                {
                    if (std::abs(augmented[row][column]) >
                        std::abs(augmented[pivot][column]))
                    {
                        pivot = row;
                    }
                }

                if (std::abs(augmented[pivot][column]) < 0.000001f)
                    return false;

                if (pivot != column)

                {
                    for (int k = 0; k < 8; ++k)
                    {
                        std::swap(
                            augmented[pivot][k],
                            augmented[column][k]
                        );
                    }
                }

                const float divisor = augmented[column][column];

                for (int k = 0; k < 8; ++k)
                    augmented[column][k] /= divisor;

                for (int row = 0; row < 4; ++row)
                {
                    if (row == column)
                        continue;


                    const float factor = augmented[row][column];

                    for (int k = 0; k < 8; ++k)
                    {
                        augmented[row][k] -=
                            factor * augmented[column][k];
                    }
                }
            }

            for (int row = 0; row < 4; ++row)
            {
                for (int column = 0; column < 4; ++column)
                {
                    result.elements[column * 4 + row] =
                        augmented[row][column + 4];

                }
            }

            return true;
        }
    }

    void GamePanel::OnSSBUIRender(EditorContext& context)
    {
        const bool runtimeVisible = context.GetRuntime() != nullptr &&
            context.GetPlayState() != EditorPlayState::Edit;
        if (!runtimeVisible) LoadSplashTexture();
        if (!SSB::UI::Immediate::Begin("Game", nullptr,
            SSB::UI::Immediate::WindowNoScrollWithMouse | SSB::UI::Immediate::WindowNoScrollbar))
        {
            SSB::UI::Immediate::End();
            return;
        }

        const SSB::UI::Immediate::Float2 availableSize = SSB::UI::Immediate::GetContentRegionAvail();

        const int width = std::max(

            1,
            static_cast<int>(availableSize.x)
        );

        const int height = std::max(
            1,
            static_cast<int>(availableSize.y)
        );

        if (!m_Framebuffer.IsValid())
            m_Framebuffer.Initialize(width, height);
        else
            m_Framebuffer.Resize(width, height);

        if (!m_Framebuffer.IsValid())
        {
            SSB::UI::Immediate::TextUnformatted(
                "Unable to initialize Game framebuffer."

            );

            SSB::UI::Immediate::End();
            return;
        }

        GLint previousFramebuffer = 0;
        GLint previousViewport[4]{};

        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &previousFramebuffer);
        glGetIntegerv(GL_VIEWPORT, previousViewport);

        m_Framebuffer.Bind();

        glViewport(0, 0, width, height);

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        glDepthMask(GL_TRUE);

        glClearColor(0.055f, 0.06f, 0.075f, 1.0f);

        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );

        if (runtimeVisible)
        {
            Engine* runtime = context.GetRuntime();

            if (runtime)
            {
                if (!m_Renderer.IsInitialized())
                    m_Renderer.Initialize();

                if (m_Renderer.IsInitialized())

                {
                    const float aspectRatio =
                        static_cast<float>(width) / static_cast<float>(height);
                    const SSB::SceneEntity* gameCamera = nullptr;
                    for (const auto& [runtimeID, candidate] : runtime->GetScene().GetEntities())
                    {
                        (void)runtimeID;
                        if (!candidate || !candidate->Active || !candidate->Camera.Enabled)
                            continue;
                        if (!gameCamera || candidate->Camera.Primary)
                            gameCamera = candidate.get();
                        if (candidate->Camera.Primary)
                            break;
                    }

                    m_Camera.SetAspectRatio(aspectRatio);
                    Mat4 projection{};
                    if (gameCamera)
                    {
                        const SSB::Vector3 position = gameCamera->TransformData.Position;
                        const SSB::Vector3 forward =
                            gameCamera->TransformData.Rotation.Rotate({ 0.0f, 0.0f, -1.0f });
                        m_Camera.SetTarget({
                            position.X + forward.X,
                            position.Y + forward.Y,
                            position.Z + forward.Z
                        });
                        m_Camera.SetPosition({ position.X, position.Y, position.Z });
                        const SSB::Matrix4 runtimeProjection =
                            gameCamera->Camera.GetProjection(aspectRatio);
                        for (int i = 0; i < 16; ++i)
                            projection.elements[i] = runtimeProjection.M[i];
                    }
                    else
                    {
                        projection = m_Camera.GetProjectionMatrix();
                    }

                    const Mat4 view = m_Camera.GetViewMatrix();

                    const Mat4 viewProjection =
                        MultiplyMatrices(projection, view);

                    Mat4 inverseViewProjection{};

                    if (InvertMatrix(
                        viewProjection,
                        inverseViewProjection))

                    {
                        const Vec3& position = m_Camera.GetPosition();

                        const float cameraPosition[3]{
                            position.x,
                            position.y,
                            position.z
                        };

                        m_Renderer.RenderRuntimeScene(
                            viewProjection.elements,
                            inverseViewProjection.elements,
                            cameraPosition,
                            0.0f,
                            runtime->GetScene(),
                            runtime->GetLightingSystem().GetLights(),
                            runtime->GetLightingSystem().AreShadowsEnabled()
                        );
                    }

                }
            }
        }

        glBindFramebuffer(
            GL_FRAMEBUFFER,
            static_cast<GLuint>(previousFramebuffer)
        );

        glViewport(
            previousViewport[0],
            previousViewport[1],
            previousViewport[2],
            previousViewport[3]
        );

        const SSB::UI::Immediate::TextureId gameTexture = static_cast<SSB::UI::Immediate::TextureId>(static_cast<intptr_t>(
            runtimeVisible || m_SplashTexture == 0
                ? m_Framebuffer.GetColorAttachment() : m_SplashTexture));
        SSB::UI::Immediate::Image(
            gameTexture,
            availableSize,
            SSB::UI::Immediate::Float2(0.0f, 1.0f),
            SSB::UI::Immediate::Float2(1.0f, 0.0f)
        );
        if (!runtimeVisible)
        {
            const SSB::UI::Immediate::Float2 min = SSB::UI::Immediate::GetItemRectMin();
            const SSB::UI::Immediate::Float2 max = SSB::UI::Immediate::GetItemRectMax();
            const char* title = "SSB Engine";
            const SSB::UI::Immediate::Float2 textSize = SSB::UI::Immediate::GetFont()->CalcTextSizeA(48.0f,
                availableSize.x, 0.0f, title);
            const SSB::UI::Immediate::Float2 textPos((min.x + max.x - textSize.x) * 0.5f,
                (min.y + max.y - textSize.y) * 0.5f);
            SSB::UI::Immediate::GetWindowDrawList()->AddText(textPos,
                SSB_COLOR32(230, 242, 255, 255), title, 48.0f);
        }

        SSB::UI::Immediate::End();
    }
}

