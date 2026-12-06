#pragma once
#include "SSB/Renderer/RendererAPI.h"
#include <glad/gl.h>

namespace SSB::Renderer
{
    class SSB_RENDERER_API Renderbuffer
    {
    public:
        Renderbuffer() = default;

        ~Renderbuffer();

        bool Create(
            int width,
            int height,
            GLenum format = GL_DEPTH24_STENCIL8
        );

        void Bind() const;
        void Unbind() const;
        void Destroy();

    private:
        GLuint m_id = 0;
    };
}
