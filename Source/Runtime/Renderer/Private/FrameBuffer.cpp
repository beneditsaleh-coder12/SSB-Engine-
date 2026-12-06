#include "SSB/Renderer/Framebuffer.h"

namespace SSB::Renderer
{
    Framebuffer::~Framebuffer() { Destroy(); }

    bool Framebuffer::Create()
    {
        if (m_id) return false;
        glGenFramebuffers(1, &m_id);
        return m_id != 0;
    }

    bool Framebuffer::AttachColorTexture(GLuint texture)
    {
        if (!m_id || !texture) return false;

        Bind();

        glFramebufferTexture2D(

            GL_FRAMEBUFFER,
            GL_COLOR_ATTACHMENT0,
            GL_TEXTURE_2D,
            texture,
            0
        );

        return IsComplete();
    }

    bool Framebuffer::IsComplete() const
    {
        if (!m_id) return false;

        Bind();
        return glCheckFramebufferStatus(GL_FRAMEBUFFER)
            == GL_FRAMEBUFFER_COMPLETE;
    }

    void Framebuffer::Bind() const
    {
        glBindFramebuffer(GL_FRAMEBUFFER, m_id);
    }

    void Framebuffer::Unbind()
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void Framebuffer::Destroy()
    {
        if (m_id)
        {
            glDeleteFramebuffers(1, &m_id);
            m_id = 0;
        }
    }

}
