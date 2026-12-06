#include "SSB/Renderer/IndexBuffer.h"

namespace SSB::Renderer
{
    IndexBuffer::~IndexBuffer()
    {
        Destroy();
    }

    bool IndexBuffer::Create(const GLuint* indices, std::size_t count)
    {
        if (m_id || !indices || count == 0)
            return false;

        glGenBuffers(1, &m_id);
        if (!m_id)
            return false;

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_id);
        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(count * sizeof(GLuint)),
            indices,
            GL_STATIC_DRAW
        );

        m_count = count;
        return true;
    }

    void IndexBuffer::Bind() const
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_id);
    }


    void IndexBuffer::Unbind() const
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }

    void IndexBuffer::Destroy()
    {
        if (m_id)
        {
            glDeleteBuffers(1, &m_id);
            m_id = 0;
            m_count = 0;
        }
    }

    std::size_t IndexBuffer::GetCount() const
    {
        return m_count;

    }
}
