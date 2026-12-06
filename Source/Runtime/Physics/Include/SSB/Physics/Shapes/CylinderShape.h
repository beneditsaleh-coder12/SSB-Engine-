#pragma once

#include "../Math/Vector3.h"

namespace SSB::Physics
{
    struct CylinderShape
    {
        float Radius{ 0.5f };
        float Height{ 1.0f };

        constexpr CylinderShape(
            float radius = 0.5f,
            float height = 1.0f)
            : Radius{ radius > 0.0f ? radius : 0.0f },
            Height{ height > 0.0f ? height : 0.0f }
        {
        }

        [[nodiscard]] constexpr Vector3 GetHalfExtents() const
        {
            return { Radius, Height * 0.5f, Radius };
        }
    };
}
