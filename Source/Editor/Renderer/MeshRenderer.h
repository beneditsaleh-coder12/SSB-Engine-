#pragma once

#include <glad/gl.h>

#include "Mesh.h"
#include "RendererMaterial.h"
#include "DirectionalLight.h"
#include <SSB/Lighting/LightingSystem.h>
#include <vector>

namespace SSB::Editor
{
    class MeshRenderer
    {
    public:
        MeshRenderer() = default;
        ~MeshRenderer();

        MeshRenderer(const MeshRenderer&) = delete;
        MeshRenderer& operator=(const MeshRenderer&) = delete;

        bool Initialize();

        bool UploadMesh(const Mesh& mesh);
        bool BeginShadowPass(const float* lightViewProjection) const;
        void RenderShadow(const float* modelMatrix) const;
        void EndShadowPass() const;

        void Render(
            const float* viewProjection,
            const float* modelMatrix,
            const float* cameraPosition,
            const float* lightViewProjection,
            bool shadowsEnabled,
            const RenderMaterial& material,
            const std::vector<SSB::Lighting::LightData>& lights,
            GLuint albedoTexture = 0
        ) const;

        void Shutdown();

        bool IsInitialized() const;
        GLsizei GetIndexCount() const;

    private:
        void ReleaseMeshBuffers();
        GLuint m_VAO = 0;
        GLuint m_VBO = 0;
        GLuint m_EBO = 0;
        GLuint m_ShaderProgram = 0;
        GLuint m_ShadowProgram = 0;
        GLuint m_ShadowFramebuffer = 0;
        GLuint m_ShadowTexture = 0;
        mutable GLint m_PreviousFramebuffer = 0;
        mutable GLint m_PreviousViewport[4]{};

        GLsizei m_IndexCount = 0;

        GLint m_ViewProjectionLocation = -1;
        GLint m_ModelLocation = -1;
        GLint m_BaseColorLocation = -1;
        GLint m_AmbientLocation = -1;
        GLint m_MetallicLocation = -1;
        GLint m_RoughnessLocation = -1;
        GLint m_CameraPositionLocation = -1;
        GLint m_LightViewProjectionLocation = -1;
        GLint m_ShadowEnabledLocation = -1;
        GLint m_ShadowMapLocation = -1;
        GLint m_AlbedoTextureLocation = -1;
        GLint m_HasAlbedoTextureLocation = -1;
        GLint m_ShadowModelLocation = -1;
        GLint m_ShadowLightViewProjectionLocation = -1;
        GLint m_LightCountLocation = -1;
        GLint m_LightPositionTypeLocation = -1;
        GLint m_LightDirectionRangeLocation = -1;
        GLint m_LightColorIntensityLocation = -1;
        GLint m_LightSpotCosLocation = -1;
    };
}
