#pragma once

#include "../Math/Vector2.h"

namespace SSB::Physics
{
    struct BoxShape2D
    {
        Vector2 HalfExtents{ 0.5f, 0.5f };

        constexpr BoxShape2D() = default;

        constexpr explicit BoxShape2D(const Vector2& size)
            : HalfExtents{ size * 0.5f }
        {
        }

        [[nodiscard]] constexpr Vector2 GetSize() const

        {
            return HalfExtents * 2.0f;
        }

        constexpr void SetSize(const Vector2& size)
        {
            HalfExtents = size * 0.5f;
        }
    };
}
