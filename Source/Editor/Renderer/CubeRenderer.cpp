#include "CubeRenderer.h"

#include <vector>
#include <iostream>

namespace SSB::Editor
{
    namespace
    {
        GLuint CompileCubeShader(GLenum type, const char* source)
        {
            GLuint shader = glCreateShader(type);

            glShaderSource(shader, 1, &source, nullptr);
            glCompileShader(shader);

            GLint success = GL_FALSE;
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

            if (!success)
            {
                GLint length = 0;

                glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);

                std::vector<char> log(
                    static_cast<size_t>(length + 1)
                );

                glGetShaderInfoLog(
                    shader,
                    length,
                    nullptr,
                    log.data()
                );

                std::cerr << "Cube shader error:\n"
                    << log.data() << '\n';

                glDeleteShader(shader);
                return 0;
            }

            return shader;
        }

        GLuint CreateCubeProgram()
        {
            const char* vertexSource = R"(
                #version 450 core

                layout(location = 0) in vec3 aPosition;
                layout(location = 1) in vec3 aNormal;

                uniform mat4 uViewProjection;
                uniform mat4 uModel;

                out vec3 vNormal;

                void main()
                {
                    mat3 normalMatrix = 

transpose(inverse(mat3(uModel)));

                    vNormal = normalize(normalMatrix * aNormal);

                    gl_Position =
                        uViewProjection *
                        uModel *
                        vec4(aPosition, 1.0);
                }
            )";

            const char* fragmentSource = R"(
                #version 450 core

                in vec3 vNormal;

                uniform vec3 uLightDirection;
                uniform vec3 uLightColor;
                uniform float uLightIntensity;

                out vec4 FragColor;

                void main()
                {
                    vec3 normal = normalize(vNormal);
                    vec3 lightDirection = normalize(-uLightDirection);

                    float diffuse =
                        max(dot(normal, lightDirection), 0.0);

                    vec3 baseColor = vec3(0.72, 0.74, 0.79);

                    vec3 ambient = baseColor * 0.22;

                    vec3 directLight =
                        baseColor *

                        uLightColor *
                        diffuse *
                        uLightIntensity;

                    FragColor = vec4(ambient + directLight, 1.0);
                }
            )";

            GLuint vertexShader =
                CompileCubeShader(GL_VERTEX_SHADER, vertexSource);

            GLuint fragmentShader =
                CompileCubeShader(GL_FRAGMENT_SHADER, fragmentSource);

            if (!vertexShader || !fragmentShader)
            {

                if (vertexShader)
                    glDeleteShader(vertexShader);

                if (fragmentShader)
                    glDeleteShader(fragmentShader);

                return 0;
            }

            GLuint program = glCreateProgram();

            glAttachShader(program, vertexShader);
            glAttachShader(program, fragmentShader);
            glLinkProgram(program);

            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);


            GLint success = GL_FALSE;

            glGetProgramiv(program, GL_LINK_STATUS, &success);

            if (!success)
            {
                GLint length = 0;
                glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);

                std::vector<char> log(
                    static_cast<size_t>(length + 1)
                );

                glGetProgramInfoLog(
                    program,
                    length,
                    nullptr,
                    log.data()

                );

                std::cerr << "Cube program error:\n"
                    << log.data() << '\n';

                glDeleteProgram(program);
                return 0;
            }

            return program;
        }
    }

    bool CubeRenderer::Initialize()
    {
        if (IsInitialized())
            return true;

        m_ShaderProgram = CreateCubeProgram();


        if (!m_ShaderProgram)
            return false;

        m_ViewProjectionLocation =
            glGetUniformLocation(
                m_ShaderProgram,
                "uViewProjection"
            );

        m_ModelLocation =
            glGetUniformLocation(
                m_ShaderProgram,
                "uModel"
            );

        m_LightDirectionLocation =
            glGetUniformLocation(
                m_ShaderProgram,
                "uLightDirection"
            );


        m_LightColorLocation =
            glGetUniformLocation(
                m_ShaderProgram,
                "uLightColor"
            );

        m_LightIntensityLocation =
            glGetUniformLocation(
                m_ShaderProgram,
                "uLightIntensity"
            );

        const float vertices[] =
        {
            -0.5f,-0.5f, 0.5f,  0,0,1,
             0.5f,-0.5f, 0.5f,  0,0,1,
             0.5f, 0.5f, 0.5f,  0,0,1,
            -0.5f, 0.5f, 0.5f,  0,0,1,

             0.5f,-0.5f,-0.5f,  0,0,-1,

            -0.5f,-0.5f,-0.5f,  0,0,-1,
            -0.5f, 0.5f,-0.5f,  0,0,-1,
             0.5f, 0.5f,-0.5f,  0,0,-1,

            -0.5f,-0.5f,-0.5f, -1,0,0,
            -0.5f,-0.5f, 0.5f, -1,0,0,
            -0.5f, 0.5f, 0.5f, -1,0,0,
            -0.5f, 0.5f,-0.5f, -1,0,0,

             0.5f,-0.5f, 0.5f,  1,0,0,
             0.5f,-0.5f,-0.5f,  1,0,0,
             0.5f, 0.5f,-0.5f,  1,0,0,
             0.5f, 0.5f, 0.5f,  1,0,0,

            -0.5f, 0.5f, 0.5f,  0,1,0,
             0.5f, 0.5f, 0.5f,  0,1,0,
             0.5f, 0.5f,-0.5f,  0,1,0,
            -0.5f, 0.5f,-0.5f,  0,1,0,

            -0.5f,-0.5f,-0.5f,  0,-1,0,
             0.5f,-0.5f,-0.5f,  0,-1,0,

             0.5f,-0.5f, 0.5f,  0,-1,0,
            -0.5f,-0.5f, 0.5f,  0,-1,0
        };

        const GLuint indices[] =
        {
             0, 1, 2,  0, 2, 3,
             4, 5, 6,  4, 6, 7,
             8, 9,10,  8,10,11,
            12,13,14, 12,14,15,
            16,17,18, 16,18,19,
            20,21,22, 20,22,23
        };

        glGenVertexArrays(1, &m_VAO);
        glGenBuffers(1, &m_VBO);
        glGenBuffers(1, &m_EBO);

        glBindVertexArray(m_VAO);

        glBindBuffer(GL_ARRAY_BUFFER,

            m_VBO);

        glBufferData(
            GL_ARRAY_BUFFER,
            sizeof(vertices),
            vertices,
            GL_STATIC_DRAW
        );

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);

        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER,
            sizeof(indices),
            indices,
            GL_STATIC_DRAW
        );

        glVertexAttribPointer(

            0,
            3,
            GL_FLOAT,
            GL_FALSE,
            6 * sizeof(float),
            nullptr
        );

        glEnableVertexAttribArray(0);

        glVertexAttribPointer(
            1,
            3,
            GL_FLOAT,
            GL_FALSE,
            6 * sizeof(float),
            reinterpret_cast<void*>(3 * sizeof(float))
        );

        glEnableVertexAttribArray(1);


        glBindVertexArray(0);

        return true;
    }

    void CubeRenderer::Render(
        const float* viewProjection,
        const float* model,
        const DirectionalLight& light
    ) const
    {
        if (!IsInitialized() || !viewProjection || !model)
            return;

        glUseProgram(m_ShaderProgram);

        glUniformMatrix4fv(
            m_ViewProjectionLocation,
            1,

            GL_FALSE,
            viewProjection
        );

        glUniformMatrix4fv(
            m_ModelLocation,
            1,
            GL_FALSE,
            model
        );

        glUniform3fv(
            m_LightDirectionLocation,
            1,
            light.Direction
        );

        glUniform3fv(
            m_LightColorLocation,
            1,
            light.Color

        );

        glUniform1f(
            m_LightIntensityLocation,
            light.Intensity
        );

        glBindVertexArray(m_VAO);

        glDrawElements(
            GL_TRIANGLES,
            36,
            GL_UNSIGNED_INT,
            nullptr
        );

        glBindVertexArray(0);
        glUseProgram(0);
    }

    void CubeRenderer::Shutdown()

    {
        if (m_EBO)
            glDeleteBuffers(1, &m_EBO);

        if (m_VBO)
            glDeleteBuffers(1, &m_VBO);

        if (m_VAO)
            glDeleteVertexArrays(1, &m_VAO);

        if (m_ShaderProgram)
            glDeleteProgram(m_ShaderProgram);

        m_EBO = 0;
        m_VBO = 0;
        m_VAO = 0;
        m_ShaderProgram = 0;

        m_ViewProjectionLocation = -1;
        m_ModelLocation = -1;

        m_LightDirectionLocation = -1;
        m_LightColorLocation = -1;
        m_LightIntensityLocation = -1;
    }

    bool CubeRenderer::IsInitialized() const
    {
        return
            m_VAO != 0 &&
            m_VBO != 0 &&
            m_EBO != 0 &&
            m_ShaderProgram != 0;
    }
}

