#include "SSB/Renderer/StorageBuffer.h"

namespace SSB::Renderer
{

    StorageBuffer::~StorageBuffer() { Destroy(); }

    bool StorageBuffer::Create(
        const void* data, std::size_t size, GLuint binding)
    {
        if (m_id || size == 0) return false;

        glGenBuffers(1, &m_id);
        if (!m_id) return false;

        glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_id);
        glBufferData(GL_SHADER_STORAGE_BUFFER, size, data, GL_DYNAMIC_DRAW);
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, binding, m_id);


        m_binding = binding;
        m_size = size;
        return true;
    }

    void StorageBuffer::Update(const void* data, std::size_t size)
    {
        if (!m_id || !data || size > m_size) return;

        glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_id);
        glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, size, data);
    }

    void StorageBuffer::Bind() const
    {

        if (m_id)
            glBindBufferBase(GL_SHADER_STORAGE_BUFFER, m_binding, m_id);
    }

    void StorageBuffer::Destroy()
    {
        if (m_id)
        {
            glDeleteBuffers(1, &m_id);
            m_id = 0;
            m_size = 0;
        }
    }
}
