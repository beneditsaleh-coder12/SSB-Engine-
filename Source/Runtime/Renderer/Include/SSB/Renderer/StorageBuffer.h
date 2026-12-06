#pragma once
#include "SSB/Renderer/RendererAPI.h"
#include <glad/gl.h>
#include <cstddef>

namespace SSB::Renderer
{
    class SSB_RENDERER_API StorageBuffer
    {
    public:
        StorageBuffer() = default;
        ~StorageBuffer();

        bool Create(const void* data, std::size_t size, GLuint binding);
        void Update(const void* data, std::size_t size);
        void Bind() const;
        void Destroy();

    private:

        GLuint m_id = 0;
        GLuint m_binding = 0;
        std::size_t m_size = 0;
    };
}


