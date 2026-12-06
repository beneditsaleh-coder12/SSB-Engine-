#include "SSB/Renderer/VertexBufferLayout.h"

namespace SSB::Renderer
{

    void VertexBufferLayout::AddFloat(
        GLuint index,
        GLint count,
        GLsizei stride,
        std::size_t offset
    )
    {
        if (count < 1 || count > 4 || stride <= 0)
            return;

        m_attributes.push_back({
            index, count, GL_FLOAT, GL_FALSE, stride, offset
            });
    }

    const std::vector<VertexAttribute>&
        VertexBufferLayout::GetAttributes() const
    {
        return m_attributes;

    }
}
