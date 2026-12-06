#pragma once

#include <SSB/Physics/Math/Vector3.h>

namespace SSB::Physics
{
    struct AABB
    {
        Vector3 Min{};
        Vector3 Max{};

        [[nodiscard]] bool Overlaps(const AABB& other) const noexcept
        {
            return Min.x <= other.Max.x && Max.x >= other.Min.x &&
                Min.y <= other.Max.y && Max.y >= other.Min.y &&
                Min.z <= other.Max.z && Max.z >= other.Min.z;

        }

        [[nodiscard]] Vector3 GetCenter() const noexcept
        {
            return (Min + Max) * 0.5f;
        }

        [[nodiscard]] Vector3 GetExtents() const noexcept
        {
            return (Max - Min) * 0.5f;
        }

        void Expand(float amount) noexcept
        {
            const Vector3 expansion{ amount, amount, amount };
            Min -= expansion;
            Max += expansion;
        }

    };
}


