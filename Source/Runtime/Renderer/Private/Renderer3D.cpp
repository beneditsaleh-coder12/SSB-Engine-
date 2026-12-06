#include "SSB/Renderer/Renderer3D.h"

namespace SSB::Renderer
{
    void Renderer3D::Begin() const
    {
    }

    void Renderer3D::DrawTriangles(GLsizei vertexCount) const
    {
        glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    }

    void Renderer3D::End() const
    {
    }

}
