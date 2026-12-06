#include "SSB/Renderer/Sampler.h"

namespace SSB::Renderer
{
    Sampler::~Sampler() 
    { 
        Destroy(); 
    }


    bool Sampler::Create(GLenum minFilter, GLenum magFilter, GLenum wrap)
    {
        if (m_id) return false;

        glGenSamplers(1, &m_id);
        if (!m_id) return false;

        glSamplerParameteri(m_id, GL_TEXTURE_MIN_FILTER, minFilter);
        glSamplerParameteri(m_id, GL_TEXTURE_MAG_FILTER, magFilter);
        glSamplerParameteri(m_id, GL_TEXTURE_WRAP_S, wrap);
        glSamplerParameteri(m_id, GL_TEXTURE_WRAP_T, wrap);

        return true;
    }

    void Sampler::Bind(GLuint unit) const
    {
        glBindSampler(unit, m_id);
    }

    void Sampler::Destroy()
    {
        if (m_id)
        {
            glDeleteSamplers(1, &m_id);
            m_id = 0;
        }
    }
}
