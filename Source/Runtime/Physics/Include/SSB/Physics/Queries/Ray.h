#pragma once

#include <SSB/Physics/Math/Vector3.h>


namespace SSB::Physics
{
    struct Ray
    {
        Vector3 Origin{};
        Vector3 Direction{ 0.0f, 0.0f, 1.0f };

        Ray() = default;

        Ray(const Vector3& origin, const Vector3& direction)
            : Origin{ origin },
            Direction{ direction.Normalized() }
        {
        }


        [[nodiscard]] constexpr Vector3 GetPoint(float distance) const noexcept
        {
            return Origin + Direction * distance;
        }
    };
}
