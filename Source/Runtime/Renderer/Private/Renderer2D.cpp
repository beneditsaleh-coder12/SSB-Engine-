#include "SSB/Renderer/Renderer2D.h"

namespace SSB::Renderer

{
    void Renderer2D::Begin() const
    {
    }

    void Renderer2D::DrawTriangles(GLsizei vertexCount) const
    {
        glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    }

    void Renderer2D::End() const
    {
    }
}
