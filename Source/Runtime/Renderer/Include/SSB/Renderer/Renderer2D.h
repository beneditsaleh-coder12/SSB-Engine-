#pragma once
#include "SSB/Renderer/RendererAPI.h"
#include <glad/gl.h>

namespace SSB::Renderer
{
    class SSB_RENDERER_API Renderer2D

    {
    public:
        void Begin() const;
        void DrawTriangles(GLsizei vertexCount) const;
        void End() const;
    };
}


