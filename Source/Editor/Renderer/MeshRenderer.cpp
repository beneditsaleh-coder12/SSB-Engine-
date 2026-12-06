#include "MeshRenderer.h"

#include <vector>
#include <algorithm>
#include <cstdio>
#include <cstddef>
#include<limits>
#include <array>
#include <cmath>

namespace SSB::Editor
{
    MeshRenderer::~MeshRenderer()
    {
        Shutdown();
    }

    namespace
    {
        GLuint CompileMeshShader(GLenum type, const char* source)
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

                std::fprintf(stderr, "Mesh shader error:\n%s\n", log.data());

                glDeleteShader(shader);
                return 0;
            }

            return shader;
        }

        GLuint CreateMeshProgram()
        {
            const char* vertexSource = R"(
                #version 450 core

                layout(location = 0) in vec3 aPosition;
                layout(location = 1) in vec3 aNormal;
                layout(location = 2) in vec4 aColor;
                layout(location = 3) in vec2 aUV;

                uniform mat4 uViewProjection;
                uniform mat4 uModel;
                uniform mat4 uLightViewProjection;

                out vec3 vNormal;
                out vec4 vColor;
                out vec2 vUV;
                out vec3 vWorldPosition;
                out vec4 vLightPosition;

                void main()
                {
                    vec4 worldPosition = uModel * vec4(aPosition, 1.0);

                    vNormal = mat3(transpose(inverse(uModel))) * aNormal;
                    vColor = aColor;
                    vUV = aUV;
                    vWorldPosition = worldPosition.xyz;
                    vLightPosition = uLightViewProjection * worldPosition;

                    gl_Position = uViewProjection * worldPosition;
                }
            )";

            const char* fragmentSource = R"(
                #version 450 core

                in vec3 vNormal;
                in vec4 vColor;
                in vec2 vUV;
                in vec3 vWorldPosition;
                in vec4 vLightPosition;

                uniform vec4 uBaseColor;
                uniform float uAmbientStrength;
                uniform float uMetallic;
                uniform float uRoughness;
                uniform vec3 uCameraPosition;

                uniform int uLightCount;
                uniform vec4 uLightPositionType[8];
                uniform vec4 uLightDirectionRange[8];
                uniform vec4 uLightColorIntensity[8];
                uniform vec4 uLightSpotCos[8];
                uniform sampler2D uShadowMap;
                uniform bool uShadowsEnabled;
                uniform sampler2D uAlbedoTexture;
                uniform bool uHasAlbedoTexture;

                out vec4 FragColor;

                void main()
                {
                    vec3 normal = normalize(vNormal);
                    vec4 texel = uHasAlbedoTexture ? texture(uAlbedoTexture, vUV) : vec4(1.0);
                    vec3 albedo = uBaseColor.rgb * vColor.rgb * texel.rgb;
                    vec3 ambient = albedo * uAmbientStrength;
                    vec3 direct = vec3(0.0);
                    vec3 viewDirection = normalize(uCameraPosition - vWorldPosition);
                    float specularPower = mix(128.0, 4.0, clamp(uRoughness, 0.0, 1.0));
                    vec3 specularColor = mix(vec3(0.04), albedo, clamp(uMetallic, 0.0, 1.0));
                    for (int i = 0; i < uLightCount; ++i)
                    {
                        int type = int(uLightPositionType[i].w + 0.5);
                        vec3 toLight;
                        float attenuation = 1.0;
                        if (type == 0) toLight = normalize(-uLightDirectionRange[i].xyz);
                        else {
                            vec3 delta = uLightPositionType[i].xyz - vWorldPosition;
                            float distanceToLight = length(delta);
                            toLight = distanceToLight > 0.0001 ? delta / distanceToLight : normal;
                            float range = max(uLightDirectionRange[i].w, 0.01);
                            float falloff = clamp(1.0 - distanceToLight / range, 0.0, 1.0);
                            attenuation = falloff * falloff / (1.0 + 0.08 * distanceToLight);
                            if (type == 2) {
                                float cone = dot(normalize(-toLight), normalize(uLightDirectionRange[i].xyz));
                                attenuation *= smoothstep(uLightSpotCos[i].y, uLightSpotCos[i].x, cone);
                            }
                        }
                        float diffuse = max(dot(normal, toLight), 0.0);
                        vec3 halfVector = normalize(toLight + viewDirection);
                        float specular = pow(max(dot(normal, halfVector), 0.0), specularPower);
                        vec3 radiance = uLightColorIntensity[i].rgb * (uLightColorIntensity[i].w * attenuation);
                        float visibility = 1.0;
                        if (uShadowsEnabled && i == 0 && type == 0) {
                            vec3 shadowCoord = vLightPosition.xyz / max(vLightPosition.w, 0.0001);
                            shadowCoord = shadowCoord * 0.5 + 0.5;
                            if (all(greaterThanEqual(shadowCoord, vec3(0.0))) && all(lessThanEqual(shadowCoord, vec3(1.0)))) {
                                float bias = max(0.0012 * (1.0 - dot(normal, toLight)), 0.00025);
                                vec2 texel = 1.0 / vec2(textureSize(uShadowMap, 0));
                                float shadow = 0.0;
                                for (int x=-1; x<=1; ++x) for (int y=-1; y<=1; ++y) {
                                    float depth = texture(uShadowMap, shadowCoord.xy + vec2(x,y)*texel).r;
                                    shadow += shadowCoord.z - bias > depth ? 1.0 : 0.0;
                                }
                                visibility = 1.0 - 0.78 * (shadow / 9.0);
                            }
                        }
                        direct += (albedo * diffuse * (1.0 - uMetallic) + specularColor * specular) * radiance * visibility;
                    }

                    FragColor = vec4(
                        ambient + direct,
                        uBaseColor.a * vColor.a * texel.a
                    );

                }
            )";

            GLuint vertexShader =
                CompileMeshShader(GL_VERTEX_SHADER, vertexSource);

            GLuint fragmentShader =
                CompileMeshShader(GL_FRAGMENT_SHADER, fragmentSource);

            if (!vertexShader || !fragmentShader)
            {
                if (vertexShader) glDeleteShader(vertexShader);
                if (fragmentShader) glDeleteShader(fragmentShader);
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
                glGetProgramiv(program,

                    GL_INFO_LOG_LENGTH, &length);

                std::vector<char> log(static_cast<size_t>(length + 1));
                glGetProgramInfoLog(program, length, nullptr, log.data());

                std::fprintf(stderr, "Mesh program error:\n%s\n", log.data());

                glDeleteProgram(program);
                return 0;
            }

            return program;
        }

        GLuint CreateShadowProgram()
        {
            const char* vs = R"(#version 450 core
                layout(location=0) in vec3 aPosition;
                uniform mat4 uLightViewProjection; uniform mat4 uModel;
                void main(){ gl_Position=uLightViewProjection*uModel*vec4(aPosition,1.0); })";
            const char* fs = R"(#version 450 core
                void main(){ })";
            const GLuint vertex = CompileMeshShader(GL_VERTEX_SHADER, vs);
            const GLuint fragment = CompileMeshShader(GL_FRAGMENT_SHADER, fs);
            if (!vertex || !fragment) { if(vertex)glDeleteShader(vertex); if(fragment)glDeleteShader(fragment); return 0; }
            GLuint program=glCreateProgram(); glAttachShader(program,vertex); glAttachShader(program,fragment); glLinkProgram(program);
            glDeleteShader(vertex); glDeleteShader(fragment); GLint ok=GL_FALSE; glGetProgramiv(program,GL_LINK_STATUS,&ok);
            if(!ok){glDeleteProgram(program);return 0;} return program;
        }
    }

    bool MeshRenderer::Initialize()
    {

        if (IsInitialized())
            return true;

        m_ShaderProgram = CreateMeshProgram();

        if (!m_ShaderProgram)
            return false;

        m_ShadowProgram = CreateShadowProgram();
        if (!m_ShadowProgram) { Shutdown(); return false; }

        m_ViewProjectionLocation =
            glGetUniformLocation(m_ShaderProgram, "uViewProjection");

        m_ModelLocation =
            glGetUniformLocation(m_ShaderProgram, "uModel");

        m_BaseColorLocation =


            glGetUniformLocation(m_ShaderProgram, "uBaseColor");

        m_AmbientLocation =
            glGetUniformLocation(m_ShaderProgram, "uAmbientStrength");
        m_MetallicLocation = glGetUniformLocation(m_ShaderProgram, "uMetallic");
        m_RoughnessLocation = glGetUniformLocation(m_ShaderProgram, "uRoughness");
        m_CameraPositionLocation = glGetUniformLocation(m_ShaderProgram, "uCameraPosition");
        m_LightViewProjectionLocation = glGetUniformLocation(m_ShaderProgram, "uLightViewProjection");
        m_ShadowEnabledLocation = glGetUniformLocation(m_ShaderProgram, "uShadowsEnabled");
        m_ShadowMapLocation = glGetUniformLocation(m_ShaderProgram, "uShadowMap");
        m_AlbedoTextureLocation = glGetUniformLocation(m_ShaderProgram, "uAlbedoTexture");
        m_HasAlbedoTextureLocation = glGetUniformLocation(m_ShaderProgram, "uHasAlbedoTexture");
        m_ShadowModelLocation = glGetUniformLocation(m_ShadowProgram, "uModel");
        m_ShadowLightViewProjectionLocation = glGetUniformLocation(m_ShadowProgram, "uLightViewProjection");

        m_LightCountLocation = glGetUniformLocation(m_ShaderProgram, "uLightCount");
        m_LightPositionTypeLocation = glGetUniformLocation(m_ShaderProgram, "uLightPositionType[0]");
        m_LightDirectionRangeLocation = glGetUniformLocation(m_ShaderProgram, "uLightDirectionRange[0]");
        m_LightColorIntensityLocation = glGetUniformLocation(m_ShaderProgram, "uLightColorIntensity[0]");
        m_LightSpotCosLocation = glGetUniformLocation(m_ShaderProgram, "uLightSpotCos[0]");

        if (m_ViewProjectionLocation < 0 ||
            m_ModelLocation < 0 ||
            m_BaseColorLocation < 0 ||
            m_AmbientLocation < 0 ||
            m_MetallicLocation < 0 || m_RoughnessLocation < 0 || m_CameraPositionLocation < 0 ||
            m_LightCountLocation < 0 || m_LightPositionTypeLocation < 0 ||
            m_LightDirectionRangeLocation < 0 || m_LightColorIntensityLocation < 0 ||
            m_LightSpotCosLocation < 0 || m_LightViewProjectionLocation < 0 ||
            m_ShadowEnabledLocation < 0 || m_ShadowMapLocation < 0 ||
            m_AlbedoTextureLocation < 0 || m_HasAlbedoTextureLocation < 0 ||
            m_ShadowModelLocation < 0 || m_ShadowLightViewProjectionLocation < 0)
        {
            Shutdown();
            return false;
        }

        glGenFramebuffers(1, &m_ShadowFramebuffer);
        glGenTextures(1, &m_ShadowTexture);
        glBindTexture(GL_TEXTURE_2D, m_ShadowTexture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, 2048, 2048, 0,
            GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
        const GLfloat border[] = {1.0f,1.0f,1.0f,1.0f};
        glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, border);
        glBindFramebuffer(GL_FRAMEBUFFER, m_ShadowFramebuffer);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, m_ShadowTexture, 0);
        glDrawBuffer(GL_NONE); glReadBuffer(GL_NONE);
        const bool shadowFramebufferValid = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glBindTexture(GL_TEXTURE_2D, 0);
        if (!shadowFramebufferValid) { Shutdown(); return false; }

        return true;
    }

    bool MeshRenderer::UploadMesh(const Mesh& mesh)
    {
        if (!IsInitialized() || !mesh.IsValid())
            return false;

        if (mesh.Indices.size() >
            static_cast<size_t>(std::numeric_limits<GLsizei>::max()))
        {
            return false;
        }

        if (!IsInitialized() && !Initialize())
            return false;

        ReleaseMeshBuffers();

        glGenVertexArrays(1, &m_VAO);
        glGenBuffers(1, &m_VBO);
        glGenBuffers(1, &m_EBO);

        glBindVertexArray(m_VAO);

        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

        glBufferData(
            GL_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(
                mesh.Vertices.size() * sizeof(MeshVertex)
                ),
            mesh.Vertices.data(),
            GL_STATIC_DRAW
        );


        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);

        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(
                mesh.Indices.size() * sizeof(std::uint32_t)
                ),
            mesh.Indices.data(),
            GL_STATIC_DRAW
        );

        glVertexAttribPointer(
            0, 3, GL_FLOAT, GL_FALSE,
            sizeof(MeshVertex),
            reinterpret_cast<void*>(offsetof(MeshVertex, Position))

        );
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(
            1, 3, GL_FLOAT, GL_FALSE,
            sizeof(MeshVertex),
            reinterpret_cast<void*>(offsetof(MeshVertex, Normal))
        );
        glEnableVertexAttribArray(1);

        glVertexAttribPointer(
            2, 4, GL_FLOAT, GL_FALSE,
            sizeof(MeshVertex),
            reinterpret_cast<void*>(offsetof(MeshVertex, Color))
        );
        glEnableVertexAttribArray(2);

        glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(MeshVertex),
            reinterpret_cast<void*>(offsetof(MeshVertex, UV)));
        glEnableVertexAttribArray(3);

        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);

        m_IndexCount = static_cast<GLsizei>(mesh.Indices.size());

        return true;
    }

    bool MeshRenderer::BeginShadowPass(const float* lightViewProjection) const
    {
        if (!m_ShadowFramebuffer || !m_ShadowProgram || !lightViewProjection) return false;
        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &m_PreviousFramebuffer);
        glGetIntegerv(GL_VIEWPORT, m_PreviousViewport);
        glBindFramebuffer(GL_FRAMEBUFFER, m_ShadowFramebuffer);
        glViewport(0,0,2048,2048);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(2.0f,4.0f);
        glUseProgram(m_ShadowProgram);
        glUniformMatrix4fv(m_ShadowLightViewProjectionLocation,1,GL_FALSE,lightViewProjection);
        return true;
    }

    void MeshRenderer::RenderShadow(const float* modelMatrix) const
    {
        if (!m_VAO || !modelMatrix) return;
        glUniformMatrix4fv(m_ShadowModelLocation,1,GL_FALSE,modelMatrix);
        glBindVertexArray(m_VAO);
        glDrawElements(GL_TRIANGLES,m_IndexCount,GL_UNSIGNED_INT,nullptr);
        glBindVertexArray(0);
    }

    void MeshRenderer::EndShadowPass() const
    {
        glUseProgram(0);
        glDisable(GL_POLYGON_OFFSET_FILL);
        glBindFramebuffer(GL_FRAMEBUFFER,static_cast<GLuint>(m_PreviousFramebuffer));
        glViewport(m_PreviousViewport[0],m_PreviousViewport[1],m_PreviousViewport[2],m_PreviousViewport[3]);
    }

    void MeshRenderer::Render(
        const float* viewProjection,
        const float* modelMatrix,
        const float* cameraPosition,
        const float* lightViewProjection,
        bool shadowsEnabled,
        const RenderMaterial& material,
        const std::vector<SSB::Lighting::LightData>& lights,
        GLuint albedoTexture
    ) const
    {
        if (!IsInitialized() ||
            !m_VAO ||
            !viewProjection ||
            !modelMatrix || !cameraPosition || !lightViewProjection)
        {

            return;
        }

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
            modelMatrix
        );

        glUniform4fv(
            m_BaseColorLocation,

            1,
            material.BaseColor
        );

        glUniform1f(
            m_AmbientLocation,
            material.AmbientStrength
        );
        glUniform1f(m_MetallicLocation, material.Metallic);
        glUniform1f(m_RoughnessLocation, material.Roughness);
        glUniform3fv(m_CameraPositionLocation, 1, cameraPosition);
        glUniformMatrix4fv(m_LightViewProjectionLocation,1,GL_FALSE,lightViewProjection);
        glUniform1i(m_ShadowEnabledLocation,shadowsEnabled ? 1 : 0);
        glUniform1i(m_ShadowMapLocation,7);
        glActiveTexture(GL_TEXTURE7);
        glBindTexture(GL_TEXTURE_2D,m_ShadowTexture);
        glUniform1i(m_AlbedoTextureLocation, 0);
        glUniform1i(m_HasAlbedoTextureLocation, albedoTexture != 0 ? 1 : 0);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, albedoTexture);

        constexpr int maxLights = 8;
        std::array<float, maxLights * 4> positionType{}, directionRange{}, colorIntensity{}, spotCos{};
        const int lightCount = static_cast<int>(std::min<std::size_t>(lights.size(), maxLights));
        constexpr float toRadians = 0.017453292519943295f;
        for (int i = 0; i < lightCount; ++i) {
            const auto& light = lights[static_cast<std::size_t>(i)];
            const int o = i * 4;
            positionType[o] = light.Position.X; positionType[o+1] = light.Position.Y;
            positionType[o+2] = light.Position.Z; positionType[o+3] = static_cast<float>(light.Type);
            directionRange[o] = light.Direction.X; directionRange[o+1] = light.Direction.Y;
            directionRange[o+2] = light.Direction.Z; directionRange[o+3] = light.Range;
            colorIntensity[o] = light.Color.X; colorIntensity[o+1] = light.Color.Y;
            colorIntensity[o+2] = light.Color.Z; colorIntensity[o+3] = light.Intensity;
            spotCos[o] = std::cos(light.InnerConeDegrees * toRadians);
            spotCos[o+1] = std::cos(light.OuterConeDegrees * toRadians);
        }
        glUniform1i(m_LightCountLocation, lightCount);
        glUniform4fv(m_LightPositionTypeLocation, maxLights, positionType.data());
        glUniform4fv(m_LightDirectionRangeLocation, maxLights, directionRange.data());
        glUniform4fv(m_LightColorIntensityLocation, maxLights, colorIntensity.data());
        glUniform4fv(m_LightSpotCosLocation, maxLights, spotCos.data());

        glBindVertexArray(m_VAO);

        glDrawElements(
            GL_TRIANGLES,
            m_IndexCount,
            GL_UNSIGNED_INT,
            nullptr
        );

        glBindVertexArray(0);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D,0);
        glActiveTexture(GL_TEXTURE7);
        glBindTexture(GL_TEXTURE_2D,0);
        glUseProgram(0);
    }

    void MeshRenderer::Shutdown()
    {
        ReleaseMeshBuffers();

        if (m_ShaderProgram)
            glDeleteProgram(m_ShaderProgram);
        if (m_ShadowProgram) glDeleteProgram(m_ShadowProgram);
        if (m_ShadowTexture) glDeleteTextures(1,&m_ShadowTexture);
        if (m_ShadowFramebuffer) glDeleteFramebuffers(1,&m_ShadowFramebuffer);

        m_EBO = 0;
        m_VBO = 0;
        m_VAO = 0;
        m_ShaderProgram = 0;
        m_ShadowProgram = 0; m_ShadowTexture = 0; m_ShadowFramebuffer = 0;

        m_IndexCount = 0;

        m_ViewProjectionLocation = -1;
        m_ModelLocation = -1;

        m_BaseColorLocation = -1;
        m_AmbientLocation = -1;
        m_MetallicLocation = -1;
        m_RoughnessLocation = -1;
        m_CameraPositionLocation = -1;
        m_LightViewProjectionLocation = -1; m_ShadowEnabledLocation = -1;
        m_ShadowMapLocation = -1; m_AlbedoTextureLocation = -1;
        m_HasAlbedoTextureLocation = -1; m_ShadowModelLocation = -1;
        m_ShadowLightViewProjectionLocation = -1;
        m_LightCountLocation = -1;
        m_LightPositionTypeLocation = -1;
        m_LightDirectionRangeLocation = -1;
        m_LightColorIntensityLocation = -1;
        m_LightSpotCosLocation = -1;
    }

    void MeshRenderer::ReleaseMeshBuffers()
    {
        if (m_EBO) glDeleteBuffers(1,&m_EBO);
        if (m_VBO) glDeleteBuffers(1,&m_VBO);
        if (m_VAO) glDeleteVertexArrays(1,&m_VAO);
        m_EBO=0; m_VBO=0; m_VAO=0; m_IndexCount=0;
    }

    bool MeshRenderer::IsInitialized() const
    {
        return m_ShaderProgram != 0;
    }

    GLsizei MeshRenderer::GetIndexCount() const
    {
        return m_IndexCount;
    }
}
