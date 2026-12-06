#include "SSB/Renderer/RenderState.h"

namespace SSB::Renderer
{
    void RenderState::EnableDepthTest(bool enabled)
    {
        if (enabled) glEnable(GL_DEPTH_TEST);
        else glDisable(GL_DEPTH_TEST);
    }

    void RenderState::EnableBlending(bool

        enabled)
    {
        if (enabled) glEnable(GL_BLEND);
        else glDisable(GL_BLEND);
    }

    void RenderState::SetBlendFunction(GLenum source, GLenum destination)
    {
        glBlendFunc(source, destination);
    }

    void RenderState::EnableCulling(bool enabled)
    {
        if (enabled) glEnable(GL_CULL_FACE);
        else glDisable(GL_CULL_FACE);
    }

    void RenderState::SetCullFace(GLenum

        face)
    {
        glCullFace(face);
    }
}


