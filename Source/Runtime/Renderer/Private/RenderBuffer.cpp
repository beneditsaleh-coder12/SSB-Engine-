#include "SSB/Renderer/Renderbuffer.h"

namespace SSB::Renderer
{
    Renderbuffer::~Renderbuffer() { Destroy(); }

    bool Renderbuffer::Create(int width, int height, GLenum format)
    {
        if (m_id || width <= 0 || height <= 0)
            return false;

        glGenRenderbuffers(1, &m_id);
        if (!m_id) return false;

        Bind();
        glRenderbufferStorage(
            GL_RENDERBUFFER, format, width, height
        );
        Unbind();

        return true;
    }

    void Renderbuffer::Bind() const
    {
        glBindRenderbuffer(GL_RENDERBUFFER, m_id);
    }

    void Renderbuffer::Unbind() const
    {
        glBindRenderbuffer(GL_RENDERBUFFER,

            0);
    }

    void Renderbuffer::Destroy()
    {
        if (m_id)
        {
            glDeleteRenderbuffers(1, &m_id);
            m_id = 0;
        }
    }
}
