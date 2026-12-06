#pragma once

#include "Vector3.h"

namespace SSB
{
    struct AABB
    {
        Vector3 Min = Vector3::Zero();
        Vector3 Max = Vector3::Zero();

        constexpr AABB() noexcept = default;

        constexpr AABB(
            const Vector3& minimum,
            const Vector3& maximum

        ) noexcept
            : Min(minimum), Max(maximum) {
        }

        Vector3 GetCenter() const noexcept
        {
            return (Min + Max) * 0.5f;
        }

        Vector3 GetExtents() const noexcept
        {
            return (Max - Min) * 0.5f;
        }

        bool Contains(const Vector3& point) const noexcept
        {
            return point.X >= Min.X && point.X <= Max.X &&
                point.Y >= Min.Y && point.Y <= Max.Y &&
                point.Z >= Min.Z && point.Z <=

                Max.Z;
        }

        bool IsValid() const noexcept
        {
            return Min.X <= Max.X &&
                Min.Y <= Max.Y &&
                Min.Z <= Max.Z;
        }
    };
}
