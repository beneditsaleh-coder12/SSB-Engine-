#include "SSB/Renderer/RenderCommand.h"

namespace SSB::Renderer
{

    void RenderCommand::SetViewport(int x, int y, int w, int h)
    {
        glViewport(x, y, w, h);
    }

    void RenderCommand::SetClearColor(float r, float g, float b, float a)
    {
        glClearColor(r, g, b, a);
    }

    void RenderCommand::Clear(GLbitfield mask)
    {
        glClear(mask);
    }

    void RenderCommand::DrawArrays(GLenum

        mode, GLint first, GLsizei count)
    {
        glDrawArrays(mode, first, count);
    }

    void RenderCommand::DrawIndexed(
        GLenum mode, GLsizei count, GLenum type)
    {
        glDrawElements(mode, count, type, nullptr);
    }
}
