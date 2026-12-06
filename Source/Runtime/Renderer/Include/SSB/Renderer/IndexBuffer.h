#pragma once
#include "RendererAPI.h"
#include <glad/gl.h>
#include <cstddef>

namespace SSB::Renderer
{
    class SSB_RENDERER_API IndexBuffer
    {
    public:
        IndexBuffer() = default;
        ~IndexBuffer();

        IndexBuffer(const IndexBuffer&) = delete;
        IndexBuffer& operator=(const IndexBuffer&) = delete;

        bool Create(const GLuint* indices, std::size_t count);
        void Bind() const;

        void Unbind() const;
        void Destroy();

        std::size_t GetCount() const;

    private:
        GLuint m_id = 0;
        std::size_t m_count = 0;
    };
}
