#pragma once
#include "SSB/Renderer/Texture.h"

namespace SSB::Renderer
{
    class SSB_RENDERER_API Texture2D final : public Texture
    {
    public:
        bool Create(int width, int height, const unsigned char* rgba);
        void SetFilter(GLenum minFilter,

            GLenum magFilter) const;
        void SetWrap(GLenum s, GLenum t) const;

        int GetWidth() const { return m_width; }
        int GetHeight() const { return m_height; }

    private:
        int m_width = 0;
        int m_height = 0;
    };
}
