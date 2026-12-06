#include "SSB/Renderer/ShaderUniform.h"

namespace SSB::Renderer
{
    ShaderUniform::ShaderUniform(GLint

        location)
        : m_location(location) {
    }

    ShaderUniform ShaderUniform::Find(GLuint program, const char* name)
    {
        if (!name) return ShaderUniform(-1);
        return ShaderUniform(glGetUniformLocation(program, name));
    }

    void ShaderUniform::Set(int v) const
    {
        if (m_location >= 0) glUniform1i(m_location, v);
    }

    void ShaderUniform::Set(float v) const
    {

        if (m_location >= 0) glUniform1f(m_location, v);
    }

    void ShaderUniform::Set(float x, float y) const
    {
        if (m_location >= 0) glUniform2f(m_location, x, y);
    }

    void ShaderUniform::Set(float x, float y, float z) const
    {
        if (m_location >= 0) glUniform3f(m_location, x, y, z);
    }

    void ShaderUniform::Set(float x, float y, float z, float w) const
    {

        if (m_location >= 0) glUniform4f(m_location, x, y, z, w);
    }
}





