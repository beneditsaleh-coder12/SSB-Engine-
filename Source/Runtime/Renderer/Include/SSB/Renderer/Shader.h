#pragma once
#include "../Renderer/RendererAPI.h"
#include <glad/gl.h>

namespace SSB::Renderer
{
    class SSB_RENDERER_API Shader
    {
    public:
        Shader() = default;
        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        bool Create(const char* vertex, const char* fragment);
        void Bind() const;
        void Unbind() const;
        void Destroy();

        GLuint GetID() const { return m_program; }

    private:
        GLuint Compile(GLenum type, const char* source);
        GLuint m_program = 0;
    };
}
