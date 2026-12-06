#pragma once

#include <cmath>

namespace SSB::Physics
{
    struct Vector3
    {
        float x{};
        float y{};
        float z{};

        constexpr Vector3() = default;

        constexpr Vector3(float xValue, float yValue, float zValue)
            : x{ xValue }, y{ yValue }, z{ zValue }
        {
        }

        constexpr Vector3 operator+(const Vector3& v) const
        {
            return { x + v.x, y + v.y, z + v.z };
        }

        constexpr Vector3 operator-(const Vector3& v) const
        {
            return { x - v.x, y - v.y, z - v.z };
        }

        constexpr Vector3 operator*(float scalar) const
        {
            return { x * scalar, y * scalar, z * scalar };
        }

        constexpr Vector3 operator/(float scalar) const

        {
            return { x / scalar, y / scalar, z / scalar };
        }

        constexpr Vector3& operator+=(const Vector3& v)
        {
            x += v.x;
            y += v.y;
            z += v.z;
            return *this;
        }

        constexpr Vector3& operator-=(const Vector3& v)
        {
            x -= v.x;
            y -= v.y;
            z -= v.z;
            return *this;

        }

        [[nodiscard]] constexpr float Dot(const Vector3& v) const
        {
            return x * v.x + y * v.y + z * v.z;
        }

        [[nodiscard]] constexpr Vector3 Cross(const Vector3& v) const
        {
            return {
                y * v.z - z * v.y,
                z * v.x - x * v.z,
                x * v.y - y * v.x
            };
        }

        [[nodiscard]] float Length() const
        {
            return std::sqrt(Dot(*this));

        }

        [[nodiscard]] Vector3 Normalized() const
        {
            const float length = Length();
            return length > 0.0f ? *this / length : Vector3{};
        }
    };

    [[nodiscard]] constexpr Vector3 operator*(
        float scalar, const Vector3& v)
    {
        return v * scalar;
    }
}
