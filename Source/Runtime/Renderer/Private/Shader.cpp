#include "SSB/Renderer/Shader.h"
#include <vector>
#include <iostream>

namespace SSB::Renderer
{
    Shader::~Shader() { Destroy(); }

    GLuint Shader::Compile(GLenum type, const char* source)
    {
        if (!source) return 0;

        GLuint shader = glCreateShader(type);
        if (!shader) return 0;

        glShaderSource(shader, 1, &source,

            nullptr);
        glCompileShader(shader);

        GLint success = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (!success)
        {
            GLint length = 0;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
            std::vector<char> log(length > 0 ? length : 1);
            glGetShaderInfoLog(shader, length, nullptr, log.data());

            std::cerr << "Shader error: " << log.data() << '\n';
            glDeleteShader(shader);
            return 0;

        }

        return shader;
    }

    bool Shader::Create(const char* vertex, const char* fragment)
    {
        if (m_program) return false;

        GLuint vs = Compile(GL_VERTEX_SHADER, vertex);
        if (!vs) return false;

        GLuint fs = Compile(GL_FRAGMENT_SHADER, fragment);
        if (!fs)
        {
            glDeleteShader(vs);
            return false;

        }

        GLuint program = glCreateProgram();
        if (!program)
        {
            glDeleteShader(vs);
            glDeleteShader(fs);
            return false;
        }

        glAttachShader(program, vs);
        glAttachShader(program, fs);
        glLinkProgram(program);

        glDeleteShader(vs);
        glDeleteShader(fs);

        GLint success = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &success);

        if (!success)
        {
            GLint length = 0;
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
            std::vector<char> log(length > 0 ? length : 1);
            glGetProgramInfoLog(program, length, nullptr, log.data());

            std::cerr << "Shader linking error: " << log.data() << '\n';
            glDeleteProgram(program);
            return false;
        }

        m_program = program;
        return true;
    }

    void Shader::Bind() const {

        glUseProgram(m_program);
    }
    void Shader::Unbind() const { glUseProgram(0); }

    void Shader::Destroy()
    {
        if (m_program)
        {
            glDeleteProgram(m_program);
            m_program = 0;
        }
    }
}
