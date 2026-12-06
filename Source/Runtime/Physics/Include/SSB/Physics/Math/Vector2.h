#pragma once

#include <cmath>

namespace SSB::Physics
{
    struct Vector2
    {
        float x{};
        float y{};

        constexpr Vector2() = default;

        constexpr Vector2(float xValue, float yValue)
            : x{ xValue }, y{ yValue }
        {
        }

        constexpr Vector2 operator+(const Vector2& v) const
        {
            return { x + v.x, y + v.y };
        }

        constexpr Vector2 operator-(const Vector2& v) const
        {
            return { x - v.x, y - v.y };
        }

        constexpr Vector2 operator*(float scalar) const
        {
            return { x * scalar, y * scalar };
        }

        constexpr Vector2 operator/(float scalar) const
        {

            return { x / scalar, y / scalar };
        }

        constexpr Vector2& operator+=(const Vector2& v)
        {
            x += v.x;
            y += v.y;
            return *this;
        }

        constexpr Vector2& operator-=(const Vector2& v)
        {
            x -= v.x;
            y -= v.y;
            return *this;
        }

        [[nodiscard]] constexpr float Dot(const Vector2& v) const

        {
            return x * v.x + y * v.y;
        }

        [[nodiscard]] float Length() const
        {
            return std::sqrt(Dot(*this));
        }

        [[nodiscard]] Vector2 Normalized() const
        {
            const float length = Length();
            return length > 0.0f ? *this / length : Vector2{};
        }
    };

    [[nodiscard]] constexpr Vector2 operator*(
        float scalar, const Vector2& v)

    {
        return v * scalar;
    }
}
