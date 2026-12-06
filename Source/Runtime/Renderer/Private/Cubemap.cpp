#include "SSB/Renderer/Cubemap.h"

namespace SSB::Renderer
{
    Cubemap::Cubemap()
    {
        m_target = GL_TEXTURE_CUBE_MAP;
    }

    bool Cubemap::Create(
        const unsigned char* const faces[6],
        int size)
    {
        if (m_id || !faces || size <= 0)
            return false;

        for (int i = 0; i < 6; ++i)

            if (!faces[i]) return false;

        glGenTextures(1, &m_id);
        if (!m_id) return false;

        Bind();

        for (int i = 0; i < 6; ++i)
        {
            glTexImage2D(
                GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
                0, GL_RGBA8, size, size, 0,
                GL_RGBA, GL_UNSIGNED_BYTE, faces[i]
            );
        }

        glTexParameteri(m_target, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(m_target,

            GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(m_target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(m_target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(m_target, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

        Unbind();
        return true;
    }
}
