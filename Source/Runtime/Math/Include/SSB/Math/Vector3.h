#pragma once

#include "MathAPI.h"
#include <cmath>

namespace SSB
{
    struct SSB_MATH_API Vector3
    {
        float X = 0.0f;
        float Y = 0.0f;
        float Z = 0.0f;

        constexpr Vector3() noexcept = default;

        constexpr Vector3(float x, float y, float z) noexcept
            : X(x), Y(y), Z(z) {
        }

        explicit constexpr Vector3(float value) noexcept
            : X(value), Y(value), Z(value) {
        }

        static constexpr Vector3 Zero() noexcept { return { 0, 0, 0 }; }

        static constexpr Vector3 One() noexcept { return { 1, 1, 1 }; }
        static constexpr Vector3 UnitX() noexcept { return { 1, 0, 0 }; }
        static constexpr Vector3 UnitY() noexcept { return { 0, 1, 0 }; }
        static constexpr Vector3 UnitZ() noexcept { return { 0, 0, 1 }; }

        constexpr Vector3 operator+(const Vector3& v) const noexcept
        {
            return { X + v.X, Y + v.Y, Z + v.Z };
        }

        constexpr Vector3 operator-(const Vector3& v) const noexcept
        {
            return { X - v.X, Y - v.Y, Z - v.Z };
        }

        constexpr Vector3 operator*(float s) const noexcept
        {
            return { X * s, Y * s, Z * s };
        }

        constexpr Vector3 operator/(float s) const noexcept
        {
            return { X / s, Y / s, Z / s };
        }

        constexpr Vector3 operator-() const noexcept
        {
            return { -X, -Y, -Z };
        }

        constexpr Vector3& operator+=(const Vector3& v) noexcept
        {
            X += v.X; Y += v.Y; Z += v.Z; return *this;
        }

        constexpr Vector3& operator-=(const Vector3& v) noexcept
        {
            X -= v.X; Y -= v.Y; Z -= v.Z; return *this;
        }

        constexpr Vector3& operator*=(float s) noexcept
        {
            X *= s; Y *= s; Z *= s; return *this;
        }


        constexpr bool operator==(const Vector3&) const noexcept = default;

        constexpr float LengthSquared() const noexcept
        {
            return X * X + Y * Y + Z * Z;
        }

        float Length() const noexcept
        {
            return std::sqrt(LengthSquared());
        }

        Vector3 Normalized() const noexcept
        {
            const float length = Length();
            return length > 0.0f ? *this / length : Zero();
        }

        void Normalize() noexcept
        {
            *this = Normalized();
        }

        static constexpr float Dot(
            const Vector3& a, const Vector3& b) noexcept
        {
            return a.X * b.X + a.Y * b.Y + a.Z * b.Z;
        }

        static constexpr Vector3 Cross(
            const Vector3& a, const Vector3& b) noexcept
        {
            return {
                a.Y * b.Z - a.Z * b.Y,
                a.Z * b.X - a.X * b.Z,
                a.X * b.Y - a.Y * b.X
            };
        }

        static float Distance(
            const Vector3& a, const Vector3& b) noexcept
        {
            return (b - a).Length();
        }


        static Vector3 Lerp(
            const Vector3& a, const Vector3& b, float t) noexcept
        {
            return a + (b - a) * t;
        }
    };

    constexpr Vector3 operator*(float s, const Vector3& v) noexcept
    {
        return v * s;
    }
}

