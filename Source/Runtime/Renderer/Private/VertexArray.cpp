#include "SSB/Renderer/VertexArray.h"

namespace SSB::Renderer
{
    VertexArray::~VertexArray()
    {
        Destroy();
    }

    bool VertexArray::Create()
    {
        if (m_id)
            return false;

        glGenVertexArrays(1, &m_id);
        return m_id != 0;
    }

    void VertexArray::Bind() const
    {
        glBindVertexArray(m_id);
    }

    void VertexArray::Unbind() const
    {
        glBindVertexArray(0);
    }

    void VertexArray::Destroy()
    {
        if (m_id)
        {
            glDeleteVertexArrays(1, &m_id);
            m_id = 0;
        }
    }

    void VertexArray::SetAttribute(
        GLuint index,

        GLint size,
        GLenum type,
        GLboolean normalized,
        GLsizei stride,
        std::size_t offset
    ) const
    {
        glVertexAttribPointer(
            index,
            size,
            type,
            normalized,
            stride,
            reinterpret_cast<const void*>(offset)
        );

        glEnableVertexAttribArray(index);
    }
}
