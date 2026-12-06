#pragma once
#include "../Renderer/RendererAPI.h"
#include <glad/gl.h>
#include <cstddef>

namespace SSB::Renderer
{
    class SSB_RENDERER_API VertexArray
    {
    public:
        VertexArray() = default;
        ~VertexArray();

        VertexArray(const VertexArray&) = delete;
        VertexArray& operator=(const VertexArray&) = delete;

        bool Create();
        void Bind() const;

        void Unbind() const;
        void Destroy();

        void SetAttribute(
            GLuint index,
            GLint size,
            GLenum type,
            GLboolean normalized,
            GLsizei stride,
            std::size_t offset
        ) const;

    private:
        GLuint m_id = 0;
    };
}
