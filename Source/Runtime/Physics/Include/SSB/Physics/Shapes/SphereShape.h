#pragma once

namespace SSB::Physics
{
    struct SphereShape
    {
        float Radius{ 0.5f };

        constexpr explicit SphereShape(float radius = 0.5f)
            : Radius{ radius > 0.0f ? radius : 0.0f }
        {
        }

        constexpr void SetRadius(float radius)
        {
            Radius = radius > 0.0f ? radius : 0.0f;
        }
    };
}
