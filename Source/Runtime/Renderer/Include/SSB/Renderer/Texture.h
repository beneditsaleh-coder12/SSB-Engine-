#pragma once
#include "SSB/Renderer/RendererAPI.h"
#include <glad/gl.h>

namespace SSB::Renderer

{
    class SSB_RENDERER_API Texture
    {
    public:
        virtual ~Texture();

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        void Bind(GLuint unit = 0) const;
        void Unbind() const;
        void Destroy();

        GLuint GetID() const { return m_id; }

    protected:
        Texture() = default;
        GLuint m_id = 0;
        GLenum m_target = GL_TEXTURE_2D;
    };

}


