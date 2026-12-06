#pragma once

#include <glad/gl.h>

namespace SSB::Editor
{
    class SkyRenderer
    {
    public:
        SkyRenderer() = default;
        ~SkyRenderer() = default;

        SkyRenderer(const SkyRenderer&) = delete;
        SkyRenderer& operator=(const SkyRenderer&) = delete;

        bool Initialize();

        void Render(
            const float* inverseViewProjection,
            const float* cameraPosition,
            float timeSeconds
        ) const;

        void Shutdown();

        bool IsInitialized() const;

    private:
        GLuint m_VAO = 0;
        GLuint m_ShaderProgram = 0;

        GLint m_InverseViewProjectionLocation = -1;
        GLint m_CameraPositionLocation = -1;
        GLint m_TimeLocation = -1;
    };
}