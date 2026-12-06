#pragma once

#include "MathAPI.h"
#include "Vector3.h"

namespace SSB
{
    struct SSB_MATH_API Matrix3
    {

        float M[9]{};

        constexpr Matrix3() noexcept
            : M{ 1,0,0, 0,1,0, 0,0,1 } {
        }

        explicit constexpr Matrix3(float diagonal) noexcept
            : M{ diagonal,0,0, 0,diagonal,0, 0,0,diagonal } {
        }

        static constexpr Matrix3 Identity() noexcept { return {}; }
        static constexpr Matrix3 Zero() noexcept { return Matrix3(0.0f); }

        float& At(int row, int column) noexcept
        {
            return M[column * 3 + row];
        }

        float At(int row, int column) const noexcept
        {
            return M[column * 3 + row];
        }


        Matrix3 operator+(const Matrix3& other) const noexcept;
        Matrix3 operator-(const Matrix3& other) const noexcept;
        Matrix3 operator*(const Matrix3& other) const noexcept;
        Vector3 operator*(const Vector3& vector) const noexcept;

        Matrix3 Transposed() const noexcept;
        float Determinant() const noexcept;
        bool TryInverse(Matrix3& result) const noexcept;
        Matrix3 Inversed() const noexcept;
    };
}



