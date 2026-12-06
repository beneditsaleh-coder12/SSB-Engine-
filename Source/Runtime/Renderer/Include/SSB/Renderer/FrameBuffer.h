#pragma once
#include "SSB/Renderer/RendererAPI.h"
#include <glad/gl.h>

namespace SSB::Renderer
{
    class SSB_RENDERER_API Framebuffer
    {
    public:
        Framebuffer() = default;
        ~Framebuffer();

        bool Create();
        bool AttachColorTexture(GLuint texture);
        bool IsComplete() const;

        void Bind() const;

        static void Unbind();
        void Destroy();

    private:
        GLuint m_id = 0;
    };
}





