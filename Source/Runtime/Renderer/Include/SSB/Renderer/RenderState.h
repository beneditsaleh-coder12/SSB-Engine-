#pragma once
#include "SSB/Renderer/RendererAPI.h"
#include <glad/gl.h>

namespace SSB::Renderer
{
    class SSB_RENDERER_API RenderState
    {
    public:
        static void EnableDepthTest(bool enabled);
        static void EnableBlending(bool enabled);
        static void SetBlendFunction(GLenum source, GLenum destination);
        static void EnableCulling(bool enabled);
        static void SetCullFace(GLenum face);
    };
}
