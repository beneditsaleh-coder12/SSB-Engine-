#include "EditorFramebuffer.h"

#include <glad/gl.h>

namespace SSB::Editor
{
    EditorFramebuffer::~EditorFramebuffer()
    {
        Destroy();
    }

    bool EditorFramebuffer::Initialize(int width, int height)
    {
        if (IsValid())
            return true;

        glGenFramebuffers(1, &m_Framebuffer);

        glBindFramebuffer(GL_FRAMEBUFFER, m_Framebuffer);

        glGenTextures(1, &m_ColorAttachment);
        glBindTexture(GL_TEXTURE_2D, m_ColorAttachment);

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA8,
            width,
            height,
            0,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            nullptr
        );

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glFramebufferTexture2D(
            GL_FRAMEBUFFER,
            GL_COLOR_ATTACHMENT0,
            GL_TEXTURE_2D,
            m_ColorAttachment,
            0
        );

        glGenRenderbuffers(1, &m_DepthAttachment);
        glBindRenderbuffer(GL_RENDERBUFFER, m_DepthAttachment);

        glRenderbufferStorage(
            GL_RENDERBUFFER,

            GL_DEPTH24_STENCIL8,
            width,
            height
        );

        glFramebufferRenderbuffer(
            GL_FRAMEBUFFER,
            GL_DEPTH_STENCIL_ATTACHMENT,
            GL_RENDERBUFFER,
            m_DepthAttachment
        );

        const bool complete =
            glCheckFramebufferStatus(GL_FRAMEBUFFER) ==
            GL_FRAMEBUFFER_COMPLETE;

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glBindTexture(GL_TEXTURE_2D, 0);

        glBindRenderbuffer(GL_RENDERBUFFER, 0);

        if (!complete)
        {
            Destroy();
            return false;
        }

        m_Width = width;
        m_Height = height;

        return true;
    }

    void EditorFramebuffer::Resize(int width, int height)
    {
        if (!IsValid() || width <= 0 || height <= 0)
            return;


        if (width == m_Width && height == m_Height)
            return;

        glBindTexture(GL_TEXTURE_2D, m_ColorAttachment);

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA8,
            width,
            height,
            0,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            nullptr
        );

        glBindTexture(GL_TEXTURE_2D, 0);


        glBindRenderbuffer(GL_RENDERBUFFER, m_DepthAttachment);

        glRenderbufferStorage(
            GL_RENDERBUFFER,
            GL_DEPTH24_STENCIL8,
            width,
            height
        );

        glBindRenderbuffer(GL_RENDERBUFFER, 0);

        m_Width = width;
        m_Height = height;
    }

    void EditorFramebuffer::Bind() const

    {
        glBindFramebuffer(GL_FRAMEBUFFER, m_Framebuffer);
    }

    void EditorFramebuffer::Unbind() const
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    std::uint32_t EditorFramebuffer::GetColorAttachment() const noexcept
    {
        return m_ColorAttachment;
    }

    int EditorFramebuffer::GetWidth() const noexcept

    {
        return m_Width;
    }

    int EditorFramebuffer::GetHeight() const noexcept
    {
        return m_Height;
    }

    bool EditorFramebuffer::IsValid() const noexcept
    {
        return m_Framebuffer != 0 &&
            m_ColorAttachment != 0 &&
            m_DepthAttachment != 0;
    }

    void EditorFramebuffer::Destroy()
    {
        if (m_DepthAttachment)

            glDeleteRenderbuffers(1, &m_DepthAttachment);

        if (m_ColorAttachment)
            glDeleteTextures(1, &m_ColorAttachment);

        if (m_Framebuffer)
            glDeleteFramebuffers(1, &m_Framebuffer);

        m_DepthAttachment = 0;
        m_ColorAttachment = 0;
        m_Framebuffer = 0;

        m_Width = 0;
        m_Height = 0;
    }
}
