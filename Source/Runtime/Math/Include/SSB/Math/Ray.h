#pragma once

#include "Vector3.h"

namespace SSB
{
    struct Ray
    {
        Vector3 Origin;
        Vector3 Direction = Vector3::UnitZ();

        constexpr Ray() noexcept = default;

        constexpr Ray(
            const Vector3& origin,
            const Vector3& direction
        ) noexcept

            : Origin(origin), Direction(direction) {
        }

        Vector3 GetPoint(float distance) const noexcept
        {
            return Origin + Direction * distance;
        }
    };
}
