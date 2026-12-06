#include "SSB/Renderer/Texture.h"

namespace SSB::Renderer
{
    Texture::~Texture() 
    { 
        Destroy(); 
    }


    void Texture::Bind(GLuint unit) const
    {
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(m_target, m_id);
    }

    void Texture::Unbind() const
    {
        glBindTexture(m_target, 0);
    }

    void Texture::Destroy()
    {
        if (m_id)
        {
            glDeleteTextures(1, &m_id);
            m_id = 0;
        }
    }
}






