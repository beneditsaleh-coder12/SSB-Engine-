#pragma once
#include "SSB/Renderer/RendererAPI.h"
#include <glad/gl.h>

namespace SSB::Renderer
{
    class SSB_RENDERER_API Sampler
    {
    public:
        Sampler() = default;
        ~Sampler();

        bool Create(
            GLenum minFilter = GL_LINEAR,
            GLenum magFilter = GL_LINEAR,
            GLenum wrap = GL_REPEAT
        );

        void Bind(GLuint unit) const;

        void Destroy();

    private:
        GLuint m_id = 0;
    };
}


