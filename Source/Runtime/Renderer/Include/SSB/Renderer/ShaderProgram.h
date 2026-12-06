#pragma once
#include "SSB/Renderer/RendererAPI.h"
#include <glad/gl.h>

namespace SSB::Renderer
{
    class SSB_RENDERER_API ShaderProgram
    {
    public:
        explicit ShaderProgram(GLuint id = 0);

        void SetID(GLuint id);
        GLuint GetID() const;

        void Bind() const;
        static void Unbind();

    private:
        GLuint m_id = 0;
    };
}





