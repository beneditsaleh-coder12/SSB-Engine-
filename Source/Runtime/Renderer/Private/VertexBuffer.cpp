#include "SSB/Renderer/VertexBuffer.h"

namespace SSB::Renderer
{
    VertexBuffer::~VertexBuffer()
    {
        Destroy();
    }

    bool VertexBuffer::Create(const void* data, std::size_t size)
    {
        if (m_id || !data || size == 0)
            return false;

        glGenBuffers(1, &m_id);
        if (!m_id)
            return false;

        glBindBuffer(GL_ARRAY_BUFFER, m_id);
        glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);


        return true;
    }

    void VertexBuffer::Bind() const
    {
        glBindBuffer(GL_ARRAY_BUFFER, m_id);
    }

    void VertexBuffer::Unbind() const
    {
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    void VertexBuffer::Destroy()
    {
        if (m_id)
        {
            glDeleteBuffers(1, &m_id);
            m_id = 0;

        }
    }
}

