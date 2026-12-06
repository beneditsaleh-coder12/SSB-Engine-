#include "../Include/SSB/Math/Matrix3.h"

namespace SSB
{
    Matrix3 Matrix3::operator+(const Matrix3& b) const noexcept
    {
        Matrix3 r = Zero();

        for (int i = 0; i < 9; ++i)
            r.M[i] = M[i] + b.M[i];

        return r;
    }

    Matrix3 Matrix3::operator-(const Matrix3& b) const noexcept
    {
        Matrix3 r = Zero();

        for (int i = 0; i < 9; ++i)
            r.M[i] = M[i] - b.M[i];

        return r;
    }

    Matrix3 Matrix3::operator*(const Matrix3& b) const noexcept
    {
        Matrix3 r = Zero();

        for (int row = 0; row < 3; ++row)
            for (int col = 0; col < 3; ++col)
                for (int k = 0; k < 3; ++k)
                    r.At(row, col) += At(row, k) * b.At(k, col);

        return r;
    }

    Vector3 Matrix3::operator*(const Vector3& v) const noexcept
    {
        return {

            At(0,0) * v.X + At(0,1) * v.Y + At(0,2) * v.Z,
            At(1,0) * v.X + At(1,1) * v.Y + At(1,2) * v.Z,
            At(2,0) * v.X + At(2,1) * v.Y + At(2,2) * v.Z
        };
    }

    Matrix3 Matrix3::Transposed() const noexcept
    {
        Matrix3 r = Zero();

        for (int row = 0; row < 3; ++row)
            for (int col = 0; col < 3; ++col)
                r.At(row, col) = At(col, row);

        return r;
    }

    float Matrix3::Determinant() const

        noexcept
    {
        return
            At(0, 0) * (At(1, 1) * At(2, 2) - At(1, 2) * At(2, 1))
            - At(0, 1) * (At(1, 0) * At(2, 2) - At(1, 2) * At(2, 0))
            + At(0, 2) * (At(1, 0) * At(2, 1) - At(1, 1) * At(2, 0));
    }

    bool Matrix3::TryInverse(Matrix3& result) const noexcept
    {
        const float d = Determinant();

        if (d > -1.0e-6f && d < 1.0e-6f)
            return false;

        result.At(0, 0) = At(1, 1) * At(2, 2) - At(1, 2) * At(2, 1);

        result.At(0, 1) = At(0, 2) * At(2, 1) - At(0, 1) * At(2, 2);
        result.At(0, 2) = At(0, 1) * At(1, 2) - At(0, 2) * At(1, 1);

        result.At(1, 0) = At(1, 2) * At(2, 0) - At(1, 0) * At(2, 2);
        result.At(1, 1) = At(0, 0) * At(2, 2) - At(0, 2) * At(2, 0);
        result.At(1, 2) = At(0, 2) * At(1, 0) - At(0, 0) * At(1, 2);

        result.At(2, 0) = At(1, 0) * At(2, 1) - At(1, 1) * At(2, 0);
        result.At(2, 1) = At(0, 1) * At(2, 0) - At(0, 0) * At(2, 1);
        result.At(2, 2) = At(0, 0) * At(1, 1) - At(0, 1) * At(1, 0);

        for (float& value : result.M)
            value /= d;


        return true;
    }

    Matrix3 Matrix3::Inversed() const noexcept
    {
        Matrix3 result;

        if (!TryInverse(result))
            return Identity();

        return result;
    }
}
