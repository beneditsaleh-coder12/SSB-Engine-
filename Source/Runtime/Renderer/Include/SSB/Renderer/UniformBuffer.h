#pragma once
#include "SSB/Renderer/RendererAPI.h"
#include <glad/gl.h>
#include <cstddef>

namespace SSB::Renderer
{
    class SSB_RENDERER_API UniformBuffer
    {
    public:
        UniformBuffer() = default;
        ~UniformBuffer();

        UniformBuffer(const UniformBuffer&) = delete;
        UniformBuffer& operator=(const UniformBuffer&) = delete;

        bool Create(
            const void* data,

            std::size_t size,
            GLuint binding
        );

        void Update(
            const void* data,
            std::size_t size,
            std::size_t offset = 0
        );

        void Bind() const;
        void Destroy();

    private:
        GLuint m_id = 0;
        GLuint m_binding = 0;
        std::size_t m_size = 0;
    };
}
