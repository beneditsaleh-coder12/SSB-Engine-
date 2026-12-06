#include "SSB/Renderer/Texture2D.h"

namespace SSB::Renderer
{
    bool Texture2D::Create(
        int width, int height, const unsigned char* rgba)
    {
        if (m_id || width <= 0 || height <= 0 || !rgba)
            return false;

        glGenTextures(1, &m_id);
        if (!m_id) return false;

        m_width = width;
        m_height = height;

        Bind();


        glTexImage2D(
            GL_TEXTURE_2D, 0, GL_RGBA8,
            width, height, 0,
            GL_RGBA, GL_UNSIGNED_BYTE, rgba
        );

        SetFilter(GL_LINEAR, GL_LINEAR);
        SetWrap(GL_REPEAT, GL_REPEAT);
        Unbind();

        return true;
    }

    void Texture2D::SetFilter(GLenum minFilter, GLenum magFilter) const
    {
        glBindTexture(GL_TEXTURE_2D, m_id);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);
    }

    void Texture2D::SetWrap(GLenum s, GLenum t) const
    {
        glBindTexture(GL_TEXTURE_2D, m_id);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, s);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, t);
    }
}
