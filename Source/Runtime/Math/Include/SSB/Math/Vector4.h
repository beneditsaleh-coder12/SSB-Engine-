#pragma once

#include "MathAPI.h"
#include "Vector3.h"
#include <cmath>

namespace SSB
{
    struct SSB_MATH_API Vector4
    {
        float X = 0.0f;
        float Y = 0.0f;
        float Z = 0.0f;
        float W = 0.0f;

        constexpr Vector4() noexcept = default;

        constexpr Vector4(float x, float y, float

            z, float w) noexcept
            : X(x), Y(y), Z(z), W(w) {
        }

        constexpr Vector4(const Vector3& v, float w) noexcept
            : X(v.X), Y(v.Y), Z(v.Z), W(w) {
        }

        constexpr Vector3 XYZ() const noexcept
        {
            return { X, Y, Z };
        }

        static constexpr Vector4 Zero() noexcept
        {
            return { 0, 0, 0, 0 };
        }

        constexpr Vector4 operator+(const Vector4& v) const noexcept
        {
            return { X + v.X, Y + v.Y, Z + v.Z, W + v.W };
        }

        constexpr Vector4 operator-(const

            Vector4& v) const noexcept
        {
            return { X - v.X, Y - v.Y, Z - v.Z, W - v.W };
        }

        constexpr Vector4 operator*(float s) const noexcept
        {
            return { X * s, Y * s, Z * s, W * s };
        }

        constexpr Vector4 operator/(float s) const noexcept
        {
            return { X / s, Y / s, Z / s, W / s };
        }

        constexpr bool operator==(const Vector4&) const noexcept = default;

        constexpr float LengthSquared() const noexcept
        {
            return X * X + Y * Y + Z * Z + W * W;
        }

        float Length() const noexcept
        {
            return std::sqrt(LengthSquared());
        }


        Vector4 Normalized() const noexcept
        {
            const float length = Length();
            return length > 0.0f ? *this / length : Zero();
        }

        static constexpr float Dot(
            const Vector4& a, const Vector4& b) noexcept
        {
            return a.X * b.X + a.Y * b.Y + a.Z * b.Z + a.W * b.W;
        }
    };

    constexpr Vector4 operator*(float s, const Vector4& v) noexcept
    {
        return v * s;
    }
}
