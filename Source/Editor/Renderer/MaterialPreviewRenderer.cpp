#include "MaterialPreviewRenderer.h"

#include "PrimitiveMesh.h"
#include "../Scene/EditorScene.h"

#include <glad/gl.h>

#include <algorithm>
#include <array>
#include <vector>

namespace SSB::Editor {
namespace {

Mat4 Multiply(const Mat4& a, const Mat4& b) {
    Mat4 result{};
    for (int column = 0; column < 4; ++column)
        for (int row = 0; row < 4; ++row)
            for (int k = 0; k < 4; ++k)
                result.elements[column * 4 + row] +=
                    a.elements[k * 4 + row] * b.elements[column * 4 + k];
    return result;
}

}

bool MaterialPreviewRenderer::Initialize() {
    if (m_Initialized)
        return true;

    if (!m_Framebuffer.Initialize(320, 220) || !m_Renderer.Initialize() ||
        !m_Renderer.UploadMesh(PrimitiveMesh::CreateSphere(0.82f, 48, 28))) {
        m_Renderer.Shutdown();
        return false;
    }

    m_Camera.SetTarget({0.0f, 0.0f, 0.0f});
    m_Camera.SetPosition({1.65f, 1.1f, 2.8f});
    m_Camera.SetPerspective(38.0f, 320.0f / 220.0f, 0.1f, 30.0f);
    m_Initialized = true;
    return true;
}

std::uint32_t MaterialPreviewRenderer::Render(
    const EditorMaterialSettings& settings, bool lit) {
    if (!Initialize())
        return 0;

    GLint oldFramebuffer = 0;
    GLint oldViewport[4]{};
    GLfloat oldClearColor[4]{};
    const GLboolean depthWasEnabled = glIsEnabled(GL_DEPTH_TEST);
    const GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &oldFramebuffer);
    glGetIntegerv(GL_VIEWPORT, oldViewport);
    glGetFloatv(GL_COLOR_CLEAR_VALUE, oldClearColor);

    m_Framebuffer.Bind();
    glViewport(0, 0, m_Framebuffer.GetWidth(), m_Framebuffer.GetHeight());
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glClearColor(0.075f, 0.085f, 0.11f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

    m_Camera.SetAspectRatio(static_cast<float>(m_Framebuffer.GetWidth()) /
        static_cast<float>(m_Framebuffer.GetHeight()));
    const Mat4 viewProjection = Multiply(m_Camera.GetProjectionMatrix(), m_Camera.GetViewMatrix());
    const Mat4 model = Mat4::Identity();
    const std::array<float, 16> noShadowMatrix{1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
    const Vec3& camera = m_Camera.GetPosition();
    const std::array<float, 3> cameraPosition{camera.x, camera.y, camera.z};
    RenderMaterial material{};
    std::copy(std::begin(settings.BaseColor), std::end(settings.BaseColor), std::begin(material.BaseColor));
    material.AmbientStrength = lit ? settings.AmbientStrength : 1.0f;
    material.Roughness = settings.Roughness;
    material.Metallic = settings.Metallic;

    std::vector<SSB::Lighting::LightData> lights;
    if (lit) {
        SSB::Lighting::LightData keyLight{};
        keyLight.Type = SSB::SceneLightType::Directional;
        keyLight.Direction = {-0.42f, -0.78f, -0.46f};
        keyLight.Color = {1.0f, 0.93f, 0.82f};
        keyLight.Intensity = 2.4f;
        lights.push_back(keyLight);
        SSB::Lighting::LightData fillLight{};
        fillLight.Type = SSB::SceneLightType::Directional;
        fillLight.Direction = {0.5f, -0.15f, 0.65f};
        fillLight.Color = {0.42f, 0.58f, 1.0f};
        fillLight.Intensity = 0.55f;
        lights.push_back(fillLight);
    }

    m_Renderer.Render(viewProjection.elements, model.elements, cameraPosition.data(),
        noShadowMatrix.data(), false, material, lights);

    glBindFramebuffer(GL_FRAMEBUFFER, static_cast<GLuint>(oldFramebuffer));
    glViewport(oldViewport[0], oldViewport[1], oldViewport[2], oldViewport[3]);
    glClearColor(oldClearColor[0], oldClearColor[1], oldClearColor[2], oldClearColor[3]);
    if (depthWasEnabled) glEnable(GL_DEPTH_TEST); else glDisable(GL_DEPTH_TEST);
    if (blendWasEnabled) glEnable(GL_BLEND); else glDisable(GL_BLEND);
    return m_Framebuffer.GetColorAttachment();
}

}
