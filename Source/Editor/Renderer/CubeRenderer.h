#pragma once

#include <glad/gl.h>
#include "DirectionalLight.h"

namespace SSB::Editor
{
    class CubeRenderer
    {
    public:
        CubeRenderer() = default;
        ~CubeRenderer() = default;

        CubeRenderer(const CubeRenderer&) = delete;
        CubeRenderer& operator=(const CubeRenderer&) = delete;

        bool Initialize();

        void Render(
            const float* viewProjection,
            const float* model,
            const DirectionalLight& light
        ) const;

        void Shutdown();
        bool IsInitialized() const;

    private:
        GLuint m_VAO = 0;
        GLuint m_VBO = 0;
        GLuint m_EBO = 0;
        GLuint m_ShaderProgram = 0;

        GLint m_ViewProjectionLocation = -1;
        GLint m_ModelLocation = -1;
        GLint m_LightDirectionLocation = -1;
        GLint m_LightColorLocation = -1;
        GLint m_LightIntensityLocation = -1;
    };

}





