#pragma once

namespace SSB::Editor
{
    struct DirectionalLight
    {
        float Direction[3] = { -0.4f, -1.0f, -0.3f };
        float Color[3] = { 1.0f, 0.96f, 0.88f };
        float Intensity = 1.0f;
    };
}
