#pragma once

#include "MathAPI.h"
#include <cmath>

namespace SSB
{
    struct SSB_MATH_API Vector2
    {
        float X = 0.0f;
        float Y = 0.0f;

        constexpr Vector2() noexcept = default;

        constexpr Vector2(float x, float y) noexcept
            : X(x), Y(y) {
        }


        static constexpr Vector2 Zero() noexcept { return { 0, 0 }; }
        static constexpr Vector2 One() noexcept { return { 1, 1 }; }
        static constexpr Vector2 UnitX() noexcept { return { 1, 0 }; }
        static constexpr Vector2 UnitY() noexcept { return { 0, 1 }; }

        constexpr Vector2 operator+(const Vector2& v) const noexcept
        {
            return { X + v.X, Y + v.Y };
        }

        constexpr Vector2 operator-(const Vector2& v) const noexcept
        {
            return { X - v.X, Y - v.Y };
        }

        constexpr Vector2 operator*(float s) const noexcept
        {
            return { X * s, Y * s };
        }


        constexpr Vector2 operator/(float s) const noexcept
        {
            return { X / s, Y / s };
        }

        constexpr Vector2 operator-() const noexcept
        {
            return { -X, -Y };
        }

        constexpr Vector2& operator+=(const Vector2& v) noexcept
        {
            X += v.X; Y += v.Y; return *this;
        }

        constexpr Vector2& operator-=(const Vector2& v) noexcept
        {
            X -= v.X; Y -= v.Y; return *this;
        }

        constexpr Vector2& operator*=(float s) noexcept
        {
            X *= s; Y *= s; return *this;
        }

        constexpr bool operator==(const Vector2&) const noexcept = default;

        constexpr float LengthSquared() const noexcept
        {
            return X * X + Y * Y;
        }

        float Length() const noexcept
        {
            return std::sqrt(LengthSquared());
        }

        Vector2 Normalized() const noexcept
        {
            const float length = Length();
            return length > 0.0f ? *this / length : Zero();
        }

        void Normalize() noexcept
        {
            *this = Normalized();
        }


        static constexpr float Dot(
            const Vector2& a, const Vector2& b) noexcept
        {
            return a.X * b.X + a.Y * b.Y;
        }

        static constexpr float Cross(
            const Vector2& a, const Vector2& b) noexcept
        {
            return a.X * b.Y - a.Y * b.X;
        }

        static float Distance(
            const Vector2& a, const Vector2& b) noexcept
        {
            return (b - a).Length();
        }
    };

    constexpr Vector2 operator*(float s, const Vector2& v) noexcept
    {
        return v * s;
    }
}





