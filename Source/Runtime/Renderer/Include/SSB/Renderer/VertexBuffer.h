#pragma once
#include "RendererAPI.h"
#include <glad/gl.h>
#include <cstddef>

namespace SSB::Renderer
{
    class SSB_RENDERER_API VertexBuffer
    {
    public:
        VertexBuffer() = default;
        ~VertexBuffer();

        VertexBuffer(const VertexBuffer&) = delete;
        VertexBuffer& operator=(const VertexBuffer&) = delete;

        bool Create(const void* data, std::size_t size);
        void Bind() const;

        void Unbind() const;
        void Destroy();

    private:
        GLuint m_id = 0;
    };
}

