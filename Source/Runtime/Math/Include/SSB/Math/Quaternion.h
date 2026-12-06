#pragma once

#include "MathAPI.h"
#include "Vector3.h"
#include "Matrix4.h"

namespace SSB
{
    struct SSB_MATH_API Quaternion
    {
        float X = 0.0f;
        float Y = 0.0f;
        float Z = 0.0f;
        float W = 1.0f;


        constexpr Quaternion() noexcept = default;

        constexpr Quaternion(float x, float y, float z, float w) noexcept
            : X(x), Y(y), Z(z), W(w) {
        }

        static Quaternion Identity() noexcept;
        static Quaternion FromAxisAngle(
            const Vector3& axis, float radians) noexcept;

        static Quaternion FromEuler(
            const Vector3& radians) noexcept;

        float Length() const noexcept;
        Quaternion Normalized() const noexcept;
        Quaternion Conjugated() const noexcept;

        Quaternion Inversed() const noexcept;

        Quaternion operator*(const Quaternion& q) const noexcept;

        Vector3 Rotate(const Vector3& vector) const noexcept;

        Matrix4 ToMatrix4() const noexcept;

        static Quaternion Slerp(
            const Quaternion& a,
            const Quaternion& b,
            float t
        ) noexcept;
    };
}
