#include "SkyRenderer.h"

#include <vector>

#include <iostream>

namespace SSB::Editor
{
    namespace
    {
        GLuint CompileSkyShader(GLenum type, const char* source)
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

                std::vector<char> log(static_cast<size_t>(length + 1));
                glGetShaderInfoLog(shader, length, nullptr, log.data());

                std::cerr << "Sky shader error:\n" << log.data() << '\n';

                glDeleteShader(shader);
                return 0;
            }

            return shader;
        }
    }

    bool SkyRenderer::Initialize()
    {
        if (IsInitialized())
            return true;

        const char* vertexSource = R"(
            #version 450 core

            const vec2 positions[3] = vec2[3](
                vec2(-1.0, -1.0),
                vec2( 3.0, -1.0),
                vec2(-1.0,  3.0)
            );

            out vec2 vUV;

            void main()
            {
                vec2 position = positions[gl_VertexID];

                vUV = position * 0.5 + 0.5;
                gl_Position = vec4(position, 1.0, 1.0);
            }
        )";

        const char* fragmentSource = R"(
            #version 450 core

            in vec2 vUV;
            out vec4 FragColor;

            uniform mat4 uInverseViewProjection;
            uniform vec3 uCameraPosition;
            uniform float uTime;

            float Hash(vec3 p)
            {
                p = fract(p * 0.3183099 + vec3(0.1, 0.2, 0.3));

                p *= 17.0;

                return fract(
                    p.x * p.y * p.z *
                    (p.x + p.y + p.z)
                );
            }

            float Noise(vec3 p)
            {
                vec3 i = floor(p);
                vec3 f = fract(p);

                f = f * f * (3.0 - 2.0 * f);

                float n000 = Hash(i + vec3(0, 0, 0));
                float n100 = Hash(i + vec3(1, 0, 0));
                float n010 = Hash(i + vec3(0, 1, 0));

                float n110 = Hash(i + vec3(1, 1, 0));

                float n001 = Hash(i + vec3(0, 0, 1));
                float n101 = Hash(i + vec3(1, 0, 1));
                float n011 = Hash(i + vec3(0, 1, 1));
                float n111 = Hash(i + vec3(1, 1, 1));

                float x00 = mix(n000, n100, f.x);
                float x10 = mix(n010, n110, f.x);
                float x01 = mix(n001, n101, f.x);
                float x11 = mix(n011, n111, f.x);

                return mix(
                    mix(x00, x10, f.y),
                    mix(x01, x11, f.y),
                    f.z

                );
            }

            float FBM(vec3 p)
            {
                float value = 0.0;
                float amplitude = 0.5;

                for (int i = 0; i < 5; ++i)
                {
                    value += Noise(p) * amplitude;
                    p *= 2.03;
                    amplitude *= 0.5;
                }

                return value;
            }

            void main()
            {
                vec2 ndc = vUV * 2.0 - 1.0;


                vec4 nearPoint =
                    uInverseViewProjection * vec4(ndc, -1.0, 1.0);

                vec4 farPoint =
                    uInverseViewProjection * vec4(ndc, 1.0, 1.0);

                nearPoint /= nearPoint.w;
                farPoint /= farPoint.w;

                vec3 ray = normalize(farPoint.xyz - nearPoint.xyz);

                float skyHeight = max(ray.y, 0.0);

                vec3 horizonColor = vec3(0.72, 0.79, 0.90);
                vec3 zenithColor  = vec3(0.12, 0.32, 0.62);


                vec3 skyColor = mix(
                    horizonColor,
                    zenithColor,
                    pow(skyHeight, 0.65)
                );

                // Soleil
                vec3 sunDirection = normalize(vec3(-0.4, 0.75, -0.3));

                float sun = pow(
                    max(dot(ray, sunDirection), 0.0),
                    500.0
                );

                skyColor += vec3(1.0, 0.85, 0.65) * sun * 2.0;

                // Nuages procéduraux
                float cloudHeight = max(ray.y, 

0.04);

                vec3 cloudPosition =
                    ray * (5.0 / cloudHeight);

                cloudPosition.x += uTime * 0.012;

                float cloudNoise = FBM(cloudPosition);

                float clouds = smoothstep(
                    0.53,
                    0.72,
                    cloudNoise
                );

                float cloudLighting =
                    clamp(0.75 + ray.y * 0.25, 0.0, 1.0);

                vec3 cloudColor =

                    vec3(0.94, 0.96, 1.0) * cloudLighting;

                skyColor = mix(
                    skyColor,
                    cloudColor,
                    clouds * 0.82
                );

                FragColor = vec4(skyColor, 1.0);
            }
        )";

        GLuint vertexShader =
            CompileSkyShader(GL_VERTEX_SHADER, vertexSource);

        GLuint fragmentShader =
            CompileSkyShader(GL_FRAGMENT_SHADER, fragmentSource);

        if (!vertexShader || !fragmentShader)
        {
            if (vertexShader) glDeleteShader(vertexShader);
            if (fragmentShader) glDeleteShader(fragmentShader);
            return false;
        }

        m_ShaderProgram = glCreateProgram();

        glAttachShader(m_ShaderProgram, vertexShader);
        glAttachShader(m_ShaderProgram, fragmentShader);

        glLinkProgram(m_ShaderProgram);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        GLint success = GL_FALSE;
        glGetProgramiv(m_ShaderProgram, GL_LINK_STATUS, &success);

        if (!success)
        {
            GLint length = 0;
            glGetProgramiv(m_ShaderProgram, GL_INFO_LOG_LENGTH, &length);

            std::vector<char> log(static_cast<size_t>(length + 1));
            glGetProgramInfoLog(
                m_ShaderProgram,
                length,
                nullptr,
                log.data()
            );


            std::cerr << "Sky program error:\n" << log.data() << '\n';

            glDeleteProgram(m_ShaderProgram);
            m_ShaderProgram = 0;

            return false;
        }

        m_InverseViewProjectionLocation =
            glGetUniformLocation(
                m_ShaderProgram,
                "uInverseViewProjection"
            );

        m_CameraPositionLocation =
            glGetUniformLocation(
                m_ShaderProgram,
                "uCameraPosition"

            );

        m_TimeLocation =
            glGetUniformLocation(
                m_ShaderProgram,
                "uTime"
            );

        glGenVertexArrays(1, &m_VAO);

        return true;
    }

    void SkyRenderer::Render(
        const float* inverseViewProjection,
        const float* cameraPosition,
        float timeSeconds
    ) const
    {
        if (!IsInitialized() ||
            !inverseViewProjection ||

            !cameraPosition)
        {
            return;
        }

        const GLboolean depthEnabled = glIsEnabled(GL_DEPTH_TEST);
        GLboolean previousDepthMask = GL_TRUE;

        glGetBooleanv(GL_DEPTH_WRITEMASK, &previousDepthMask);

        glDisable(GL_DEPTH_TEST);
        glDepthMask(GL_FALSE);

        glUseProgram(m_ShaderProgram);

        glUniformMatrix4fv(
            m_InverseViewProjectionLocation,

            1,
            GL_FALSE,
            inverseViewProjection
        );

        glUniform3fv(
            m_CameraPositionLocation,
            1,
            cameraPosition
        );

        glUniform1f(m_TimeLocation, timeSeconds);

        glBindVertexArray(m_VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glBindVertexArray(0);
        glUseProgram(0);

        glDepthMask(previousDepthMask);


        if (depthEnabled)
            glEnable(GL_DEPTH_TEST);
    }

    void SkyRenderer::Shutdown()
    {
        if (m_VAO)
            glDeleteVertexArrays(1, &m_VAO);

        if (m_ShaderProgram)
            glDeleteProgram(m_ShaderProgram);

        m_VAO = 0;
        m_ShaderProgram = 0;

        m_InverseViewProjectionLocation = -1;
        m_CameraPositionLocation = -1;
        m_TimeLocation = -1;
    }
    bool SkyRenderer::IsInitialized() const
    {
        return m_VAO != 0 && m_ShaderProgram != 0;
    }
}
