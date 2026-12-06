#pragma once

#include"../Math/Vector3.h"

namespace SSB::Physics
{
    struct BoxShape
    {
        Vector3 HalfExtents{ 0.5f, 0.5f, 0.5f };

        constexpr BoxShape() = default;

        constexpr explicit BoxShape(const Vector3& halfExtents)

            : HalfExtents{ halfExtents }
        {
        }

        [[nodiscard]] constexpr Vector3 GetFullSize() const
        {
            return HalfExtents * 2.0f;
        }

        constexpr void SetSize(const Vector3& size)
        {
            HalfExtents = {
                size.x * 0.5f,
                size.y * 0.5f,
                size.z * 0.5f
            };
        }
    };
}




