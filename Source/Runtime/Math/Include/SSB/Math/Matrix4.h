#pragma once

#include "MathAPI.h"
#include "Vector3.h"
#include "Vector4.h"

namespace SSB
{
    struct SSB_MATH_API Matrix4
    {
        float M[16]{};

        constexpr Matrix4() noexcept

            : M{
                1,0,0,0,
                0,1,0,0,
                0,0,1,0,
                0,0,0,1
            } {
        }

        explicit constexpr Matrix4(float diagonal) noexcept
            : M{
                diagonal,0,0,0,
                0,diagonal,0,0,
                0,0,diagonal,0,
                0,0,0,diagonal
            } {
        }

        static constexpr Matrix4 Identity() noexcept { return {}; }
        static constexpr Matrix4 Zero() noexcept { return Matrix4(0.0f); }

        float& At(int row, int column) noexcept
        {
            return M[column * 4 + row];
        }

        float At(int row, int column) const noexcept
        {
            return M[column * 4 + row];
        }

        Matrix4 operator*(const Matrix4& other) const noexcept;
        Matrix4 operator+(const Matrix4& other) const noexcept;
        Matrix4 operator-(const Matrix4& other) const noexcept;

        Vector4 operator*(const Vector4& vector) const noexcept;

        Vector3 TransformPoint(const Vector3& point) const noexcept;
        Vector3 TransformDirection(const Vector3& direction) const noexcept;


        Matrix4 Transposed() const noexcept;
        float Determinant() const noexcept;
        bool TryInverse(Matrix4& result) const noexcept;
        Matrix4 Inversed() const noexcept;

        static Matrix4 Translation(const Vector3& translation) noexcept;
        static Matrix4 Scale(const Vector3& scale) noexcept;

        static Matrix4 RotationX(float radians) noexcept;
        static Matrix4 RotationY(float radians) noexcept;
        static Matrix4 RotationZ(float radians) noexcept;

        static Matrix4 Perspective(
            float verticalFovRadians,

            float aspectRatio,
            float nearPlane,
            float farPlane
        );

        static Matrix4 Orthographic(
            float left, float right,
            float bottom, float top,
            float nearPlane, float farPlane
        );

        static Matrix4 LookAt(
            const Vector3& eye,
            const Vector3& target,
            const Vector3& up
        );
    };
}
