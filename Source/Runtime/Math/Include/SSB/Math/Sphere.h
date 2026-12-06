#pragma once

#include "Vector3.h"

namespace SSB
{
    struct Sphere
    {
        Vector3 Center = Vector3::Zero();
        float Radius = 1.0f;

        constexpr Sphere() noexcept = default;

        constexpr Sphere(

            const Vector3& center,
            float radius
        ) noexcept
            : Center(center), Radius(radius) {
        }

        bool Contains(const Vector3& point) const noexcept
        {
            return (point - Center).LengthSquared()
                <= Radius * Radius;
        }
    };
}
