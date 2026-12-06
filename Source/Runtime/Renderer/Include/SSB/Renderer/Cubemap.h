#pragma once
#include "SSB/Renderer/Texture.h"

namespace SSB::Renderer
{
    class SSB_RENDERER_API Cubemap final : public Texture
    {
    public:
        Cubemap();
        bool Create(const unsigned char* const faces[6], int size);
    };
}
