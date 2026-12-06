#include "SSB/Renderer/ShaderProgram.h"

namespace SSB::Renderer
{

    ShaderProgram::ShaderProgram(GLuint id) : m_id(id) {}

    void ShaderProgram::SetID(GLuint id)
    {
        m_id = id;
    }

    GLuint ShaderProgram::GetID() const
    {
        return m_id;
    }

    void ShaderProgram::Bind() const
    {
        glUseProgram(m_id);
    }

    void ShaderProgram::Unbind()
    {
        glUseProgram(0);

    }
}











