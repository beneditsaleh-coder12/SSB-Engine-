#pragma once

#include <string>

namespace SSB::Editor
{
    struct RenderMaterial
    {
        float BaseColor[4] = { 0.72f, 0.74f, 0.79f, 1.0f };

        float AmbientStrength = 0.22f;
        float Roughness = 0.65f;
        float Metallic = 0.0f;
        std::string AlbedoTexturePath{};
    };
}
