#pragma once

namespace SSB::Physics
{
    struct CapsuleShape
    {
        float Radius{ 0.5f };
        float Height{ 2.0f };

        constexpr CapsuleShape(
            float radius = 0.5f,
            float height = 2.0f)
            : Radius{ radius > 0.0f ? radius : 0.0f },
            Height{ height > 0.0f ? height : 0.0f }
        {

        }

        [[nodiscard]] constexpr float GetCylinderHeight() const
        {
            const float diameter = Radius * 2.0f;
            return Height > diameter ? Height - diameter : 0.0f;
        }
    };
}
