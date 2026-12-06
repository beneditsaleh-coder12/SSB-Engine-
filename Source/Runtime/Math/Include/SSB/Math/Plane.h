#pragma once

#include "Vector3.h"

namespace SSB
{
    struct Plane
    {
        Vector3 Normal = Vector3::UnitY();
        float Distance = 0.0f;

        Plane() = default;

        Plane(const Vector3& normal, float distance) noexcept
            : Normal(normal), Distance(distance) {
        }

        float SignedDistance(const Vector3& point) const noexcept
        {

            return Vector3::Dot(Normal, point) + Distance;
        }

        void Normalize() noexcept
        {
            const float length = Normal.Length();

            if (length > 0.0f)
            {
                Normal = Normal / length;
                Distance /= length;
            }
        }
    };
}
