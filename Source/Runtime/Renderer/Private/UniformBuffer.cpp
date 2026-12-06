#include "SSB/Renderer/UniformBuffer.h"

namespace SSB::Renderer
{
    UniformBuffer::~UniformBuffer()
    {
        Destroy();
    }

    bool UniformBuffer::Create(
        const void* data,
        std::size_t size,

        GLuint binding
    )
    {
        if (m_id || size == 0)
            return false;

        glGenBuffers(1, &m_id);
        if (!m_id)
            return false;

        glBindBuffer(GL_UNIFORM_BUFFER, m_id);
        glBufferData(
            GL_UNIFORM_BUFFER,
            static_cast<GLsizeiptr>(size),
            data,
            GL_DYNAMIC_DRAW
        );

        glBindBufferBase(GL_UNIFORM_BUFFER,

            binding, m_id);

        m_binding = binding;
        m_size = size;
        return true;
    }

    void UniformBuffer::Update(
        const void* data,
        std::size_t size,
        std::size_t offset
    )
    {
        if (!m_id || !data || offset > m_size || size > m_size - offset)
            return;

        glBindBuffer(GL_UNIFORM_BUFFER, m_id);
        glBufferSubData(
            GL_UNIFORM_BUFFER,

            static_cast<GLintptr>(offset),
            static_cast<GLsizeiptr>(size),
            data
        );
    }

    void UniformBuffer::Bind() const
    {
        if (m_id)
            glBindBufferBase(GL_UNIFORM_BUFFER, m_binding, m_id);
    }

    void UniformBuffer::Destroy()
    {
        if (m_id)
        {
            glDeleteBuffers(1, &m_id);
            m_id = 0;
            m_size = 0;

        }
    }
}
