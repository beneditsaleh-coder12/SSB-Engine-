#pragma once

#include "../Math/Vector3.h"

namespace SSB::Physics
{
    struct PlaneShape
    {
        Vector3 Normal{ 0.0f, 1.0f, 0.0f };
        float Distance{};

        PlaneShape() = default;

        PlaneShape(const Vector3& normal, float distance)
            : Normal{ normal.Normalized() },
            Distance{ distance }
        {
        }

    };
}


