#pragma once
#include "SSB/Renderer/RendererAPI.h"
#include <glad/gl.h>

namespace SSB::Renderer
{
    class SSB_RENDERER_API RenderCommand
    {
    public:
        static void SetViewport(int x, int y, int width, int height);
        static void SetClearColor(float r, float g, float b, float a = 1.0f);
        static void Clear(GLbitfield mask = GL_COLOR_BUFFER_BIT);

        static void DrawArrays(
            GLenum mode, GLint first, GLsizei count

        );

        static void DrawIndexed(
            GLenum mode, GLsizei count,
            GLenum type = GL_UNSIGNED_INT
        );
    };
}




