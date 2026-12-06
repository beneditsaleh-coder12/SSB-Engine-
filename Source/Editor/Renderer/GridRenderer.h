#pragma once

#include <glad/gl.h>

namespace SSB::Editor
{
    class GridRenderer
    {
    public:
        GridRenderer() = default;
        ~GridRenderer() = default;

        GridRenderer(const GridRenderer&) = delete;
        GridRenderer& operator=(const GridRenderer&) = delete;

        bool Initialize(float halfExtent = 50.0f,

            float spacing = 1.0f);
        void Render(const float* viewProjection) const;
        void Shutdown();

        bool IsInitialized() const;

    private:
        GLuint m_VAO = 0;
        GLuint m_VBO = 0;
        GLuint m_ShaderProgram = 0;

        GLint m_ViewProjectionLocation = -1;
        GLsizei m_VertexCount = 0;
    };
}
