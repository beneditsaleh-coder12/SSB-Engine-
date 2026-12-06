#pragma once

namespace SSB::Editor
{
    struct RenderSettings
    {
        bool EnableDepthTest = true;
        bool EnableBackfaceCulling = true;
        bool EnableBlending = false;
        bool ShowGrid = true;
        bool ShowSky = true;
        bool ShowWireframe = false;

        float Exposure = 1.0f;

        float Gamma = 2.2f;
    };
}








