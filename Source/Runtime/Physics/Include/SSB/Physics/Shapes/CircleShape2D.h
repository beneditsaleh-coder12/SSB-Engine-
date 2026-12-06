#pragma once

namespace SSB::Physics
{
    struct CircleShape2D
    {
        float Radius{ 0.5f };

        constexpr explicit CircleShape2D(float radius = 0.5f)
            : Radius{ radius > 0.0f ? radius : 0.0f }
        {
        }

        constexpr void SetRadius(float radius)
        {
            Radius = radius > 0.0f ? radius : 0.0f;
        }


        [[nodiscard]] constexpr float GetDiameter() const
        {
            return Radius * 2.0f;
        }
    };
}
