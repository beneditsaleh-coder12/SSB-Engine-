#pragma once
#include "SSB/Renderer/RendererAPI.h"
#include <glad/gl.h>
#include <vector>
#include <cstddef>

namespace SSB::Renderer
{
    struct VertexAttribute
    {
        GLuint index;

        GLint size;
        GLenum type;
        GLboolean normalized;
        GLsizei stride;
        std::size_t offset;
    };

    class SSB_RENDERER_API VertexBufferLayout
    {
    public:
        void AddFloat(
            GLuint index,
            GLint count,
            GLsizei stride,
            std::size_t offset
        );

        const std::vector<VertexAttribute>& GetAttributes() const;

    private:
        std::vector<VertexAttribute> m_attributes;
    };
}
