#pragma once

#include <glad/gl.h>

namespace SSB::Editor
{
    enum class EditorColliderType : int;

    class ColliderRenderer
    {
    public:
        ColliderRenderer() = default;
        ~ColliderRenderer() = default;

        ColliderRenderer(const ColliderRenderer&) = delete;
        ColliderRenderer& operator=(const ColliderRenderer&) = delete;

        bool Initialize();


        void Render(
            const float* viewProjection,
            const float* model,
            EditorColliderType colliderType
        ) const;

        void Shutdown();

        [[nodiscard]] bool IsInitialized() const noexcept;

    private:
        GLuint m_VAO = 0;
        GLuint m_VBO = 0;
        GLuint m_ShaderProgram = 0;

        GLint m_ViewProjectionLocation = -1;
        GLint m_ModelLocation = -1;
        GLint m_ColorLocation = -1;

        GLsizei m_VertexCount = 0;
    };
}
