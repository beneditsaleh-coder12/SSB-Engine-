#include "../Include/SSB/Math/Matrix4.h"

#include <cmath>
#include <algorithm>

namespace SSB
{
    Matrix4 Matrix4::operator*(const Matrix4& b) const noexcept
    {
        Matrix4 r = Zero();

        for (int row = 0; row < 4; ++row)
            for (int col = 0; col < 4; ++col)
                for (int k = 0; k < 4; ++k)
                    r.At(row, col) += At(row, k) * b.At(k, col);

        return r;
    }

    Matrix4 Matrix4::operator+(const Matrix4& b) const noexcept
    {
        Matrix4 r = Zero();

        for (int i = 0; i < 16; ++i)
            r.M[i] = M[i] + b.M[i];

        return r;
    }

    Matrix4 Matrix4::operator-(const Matrix4& b) const noexcept
    {
        Matrix4 r = Zero();

        for (int i = 0; i < 16; ++i)
            r.M[i] = M[i] - b.M[i];


        return r;
    }

    Vector4 Matrix4::operator*(const Vector4& v) const noexcept
    {
        return {
            At(0,0) * v.X + At(0,1) * v.Y + At(0,2) * v.Z + At(0,3) * v.W,
            At(1,0) * v.X + At(1,1) * v.Y + At(1,2) * v.Z + At(1,3) * v.W,
            At(2,0) * v.X + At(2,1) * v.Y + At(2,2) * v.Z + At(2,3) * v.W,
            At(3,0) * v.X + At(3,1) * v.Y + At(3,2) * v.Z + At(3,3) * v.W
        };
    }

    Vector3 Matrix4::TransformPoint(const Vector3& p) const noexcept

    {
        const Vector4 result = *this * Vector4(p, 1.0f);

        if (std::abs(result.W) > 1.0e-6f &&
            std::abs(result.W - 1.0f) > 1.0e-6f)
        {
            return result.XYZ() / result.W;
        }

        return result.XYZ();
    }

    Vector3 Matrix4::TransformDirection(const Vector3& d) const noexcept
    {
        return (*this * Vector4(d, 0.0f)).XYZ();
    }

    Matrix4 Matrix4::Transposed() const

        noexcept
    {
        Matrix4 r = Zero();

        for (int row = 0; row < 4; ++row)
            for (int col = 0; col < 4; ++col)
                r.At(row, col) = At(col, row);

        return r;
    }

    float Matrix4::Determinant() const noexcept
    {
        float a[4][4];

        for (int r = 0; r < 4; ++r)
            for (int c = 0; c < 4; ++c)
                a[r][c] = At(r, c);

        float determinant = 1.0f;


        for (int i = 0; i < 4; ++i)
        {
            int pivot = i;

            for (int r = i + 1; r < 4; ++r)
                if (std::abs(a[r][i]) > std::abs(a[pivot][i]))
                    pivot = r;

            if (std::abs(a[pivot][i]) < 1.0e-6f)
                return 0.0f;

            if (pivot != i)
            {
                for (int c = 0; c < 4; ++c)
                    std::swap(a[i][c], a[pivot][c]);

                determinant = -determinant;
            }

            const float value = a[i][i];
            determinant *= value;

            for (int c = i + 1; c < 4; ++c)
                a[i][c] /= value;

            for (int r = i + 1; r < 4; ++r)
                for (int c = i + 1; c < 4; ++c)
                    a[r][c] -= a[r][i] * a[i][c];
        }

        return determinant;
    }

    bool Matrix4::TryInverse(Matrix4& result) const noexcept
    {
        float a[4][8]{};

        for (int r = 0; r < 4; ++r)
        {

            for (int c = 0; c < 4; ++c)
                a[r][c] = At(r, c);

            a[r][r + 4] = 1.0f;
        }

        for (int i = 0; i < 4; ++i)
        {
            int pivot = i;

            for (int r = i + 1; r < 4; ++r)
                if (std::abs(a[r][i]) > std::abs(a[pivot][i]))
                    pivot = r;

            if (std::abs(a[pivot][i]) < 1.0e-6f)
                return false;

            if (pivot != i)
                for (int c = 0; c < 8; ++c)
                    std::swap(a[i][c], a[pivot][c]);


            const float divisor = a[i][i];

            for (int c = 0; c < 8; ++c)
                a[i][c] /= divisor;

            for (int r = 0; r < 4; ++r)
            {
                if (r == i)
                    continue;

                const float factor = a[r][i];

                for (int c = 0; c < 8; ++c)
                    a[r][c] -= factor * a[i][c];
            }
        }

        for (int r = 0; r < 4; ++r)
            for (int c = 0; c < 4; ++c)
                result.At(r, c) = a[r][c + 4];


        return true;
    }

    Matrix4 Matrix4::Inversed() const noexcept
    {
        Matrix4 result;

        if (!TryInverse(result))
            return Identity();

        return result;
    }

    Matrix4 Matrix4::Translation(const Vector3& t) noexcept
    {
        Matrix4 r;
        r.At(0, 3) = t.X;
        r.At(1, 3) = t.Y;

        r.At(2, 3) = t.Z;
        return r;
    }

    Matrix4 Matrix4::Scale(const Vector3& s) noexcept
    {
        Matrix4 r;
        r.At(0, 0) = s.X;
        r.At(1, 1) = s.Y;
        r.At(2, 2) = s.Z;
        return r;
    }

    Matrix4 Matrix4::RotationX(float a) noexcept
    {
        Matrix4 r;
        const float c = std::cos(a), s = std::sin(a);
        r.At(1, 1) = c; r.At(1, 2) = -s;

        r.At(2, 1) = s; r.At(2, 2) = c;
        return r;
    }

    Matrix4 Matrix4::RotationY(float a) noexcept
    {
        Matrix4 r;
        const float c = std::cos(a), s = std::sin(a);
        r.At(0, 0) = c; r.At(0, 2) = s;
        r.At(2, 0) = -s; r.At(2, 2) = c;
        return r;
    }

    Matrix4 Matrix4::RotationZ(float a) noexcept
    {
        Matrix4 r;
        const float c = std::cos(a), s = std::sin(a);

        r.At(0, 0) = c; r.At(0, 1) = -s;
        r.At(1, 0) = s; r.At(1, 1) = c;
        return r;
    }

    Matrix4 Matrix4::Perspective(
        float fov, float aspect, float nearPlane, float farPlane)
    {
        if (aspect <= 0.0f || nearPlane <= 0.0f ||
            farPlane <= nearPlane || fov <= 0.0f ||
            fov >= 3.14159265f)
            return Zero();

        const float f = 1.0f / std::tan(fov * 0.5f);

        Matrix4 r = Zero();

        r.At(0, 0) = f / aspect;
        r.At(1, 1) = f;

        r.At(2, 2) = (farPlane + nearPlane) /
            (nearPlane - farPlane);
        r.At(2, 3) = (2.0f * farPlane * nearPlane) /
            (nearPlane - farPlane);
        r.At(3, 2) = -1.0f;

        return r;
    }

    Matrix4 Matrix4::Orthographic(
        float left, float right, float bottom, float top,
        float nearPlane, float farPlane)
    {
        if (right == left || top == bottom || farPlane == nearPlane)
            return Zero();

        Matrix4 r;

        r.At(0, 0) = 2.0f / (right - left);
        r.At(1, 1) = 2.0f / (top - bottom);
        r.At(2, 2) = -2.0f / (farPlane - nearPlane);

        r.At(0, 3) = -(right + left) / (right - left);
        r.At(1, 3) = -(top + bottom) / (top - bottom);
        r.At(2, 3) = -(farPlane + nearPlane) / (farPlane - nearPlane);

        return r;
    }

    Matrix4 Matrix4::LookAt(
        const Vector3& eye,
        const Vector3& target,
        const Vector3& up)
    {
        const Vector3 forward = (target - eye).Normalized();

        const Vector3 side = Vector3::Cross(forward, up).Normalized();
        const Vector3 correctedUp = Vector3::Cross(side, forward);

        Matrix4 r;

        r.At(0, 0) = side.X;
        r.At(0, 1) = side.Y;
        r.At(0, 2) = side.Z;
        r.At(0, 3) = -Vector3::Dot(side, eye);

        r.At(1, 0) = correctedUp.X;
        r.At(1, 1) = correctedUp.Y;
        r.At(1, 2) = correctedUp.Z;
        r.At(1, 3) = -Vector3::Dot(correctedUp, eye);

        r.At(2, 0) = -forward.X;
        r.At(2, 1) = -forward.Y;
        r.At(2, 2) = -forward.Z;

        r.At(2, 3) = Vector3::Dot(forward, eye);

        return r;
    }
}
