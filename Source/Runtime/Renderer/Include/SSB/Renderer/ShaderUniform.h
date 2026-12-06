#pragma once

#include "SSB/Renderer/RendererAPI.h"
#include <glad/gl.h>

namespace SSB::Renderer
{
    class SSB_RENDERER_API ShaderUniform
    {
    public:
        ShaderUniform() = default;
        explicit ShaderUniform(GLint location);

        static ShaderUniform Find(GLuint program, const char* name);

        void Set(int value) const;
        void Set(float value) const;
        void Set(float x, float y) const;
        void Set(float x, float y, float z) const;
        void Set(float x, float y, float z, float w) const;


    private:
        GLint m_location = -1;
    };
}
