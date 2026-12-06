#pragma once

#include "EditorCamera.h"
#include "EditorFramebuffer.h"
#include "MeshRenderer.h"

#include <cstdint>

namespace SSB::Editor {

struct EditorMaterialSettings;

class MaterialPreviewRenderer {
public:
    MaterialPreviewRenderer() = default;
    ~MaterialPreviewRenderer() = default;
    MaterialPreviewRenderer(const MaterialPreviewRenderer&) = delete;
    MaterialPreviewRenderer& operator=(const MaterialPreviewRenderer&) = delete;

    [[nodiscard]] std::uint32_t Render(const EditorMaterialSettings& material, bool lit);

private:
    bool Initialize();

    EditorFramebuffer m_Framebuffer;
    EditorCamera m_Camera;
    MeshRenderer m_Renderer;
    bool m_Initialized = false;
};

}
