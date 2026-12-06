#include "../Include/SSB/Math/Quaternion.h"

#include <cmath>
#include <algorithm>

namespace SSB
{
    Quaternion Quaternion::Identity() noexcept
    {
        return {};
    }

    Quaternion Quaternion::FromAxisAngle(
        const Vector3& axis, float radians) noexcept
    {
        const Vector3 n = axis.Normalized();
        const float half = radians * 0.5f;

        const float s = std::sin(half);

        return {
            n.X * s,
            n.Y * s,
            n.Z * s,
            std::cos(half)
        };
    }

    Quaternion Quaternion::FromEuler(const Vector3& r) noexcept
    {
        const float cx = std::cos(r.X * 0.5f);
        const float sx = std::sin(r.X * 0.5f);
        const float cy = std::cos(r.Y * 0.5f);
        const float sy = std::sin(r.Y * 0.5f);
        const float cz = std::cos(r.Z * 0.5f);
        const float sz = std::sin(r.Z * 0.5f);

        return Quaternion(

            sx * cy * cz - cx * sy * sz,
            cx * sy * cz + sx * cy * sz,
            cx * cy * sz - sx * sy * cz,
            cx * cy * cz + sx * sy * sz
        ).Normalized();
    }

    float Quaternion::Length() const noexcept
    {
        return std::sqrt(X * X + Y * Y + Z * Z + W * W);
    }

    Quaternion Quaternion::Normalized() const noexcept
    {
        const float length = Length();

        if (length <= 1.0e-6f)
            return Identity();


        return { X / length, Y / length, Z / length, W / length };
    }

    Quaternion Quaternion::Conjugated() const noexcept
    {
        return { -X, -Y, -Z, W };
    }

    Quaternion Quaternion::Inversed() const noexcept
    {
        const float lengthSquared = X * X + Y * Y + Z * Z + W * W;

        if (lengthSquared <= 1.0e-12f)
            return Identity();

        const Quaternion c = Conjugated();


        return {
            c.X / lengthSquared,
            c.Y / lengthSquared,
            c.Z / lengthSquared,
            c.W / lengthSquared
        };
    }

    Quaternion Quaternion::operator*(const Quaternion& q) const noexcept
    {
        return {
            W * q.X + X * q.W + Y * q.Z - Z * q.Y,
            W * q.Y - X * q.Z + Y * q.W + Z * q.X,
            W * q.Z + X * q.Y - Y * q.X + Z * q.W,
            W * q.W - X * q.X - Y * q.Y - Z * q.Z
        };
    }

    Vector3 Quaternion::Rotate(const

        Vector3& v) const noexcept
    {
        const Quaternion q = Normalized();
        const Vector3 u{ q.X, q.Y, q.Z };

        return v + 2.0f * Vector3::Cross(
            u,
            Vector3::Cross(u, v) + q.W * v
        );
    }

    Matrix4 Quaternion::ToMatrix4() const noexcept
    {
        const Quaternion q = Normalized();

        const float xx = q.X * q.X;
        const float yy = q.Y * q.Y;
        const float zz = q.Z * q.Z;
        const float xy = q.X * q.Y;
        const float xz = q.X * q.Z;

        const float yz = q.Y * q.Z;
        const float wx = q.W * q.X;
        const float wy = q.W * q.Y;
        const float wz = q.W * q.Z;

        Matrix4 r;

        r.At(0, 0) = 1.0f - 2.0f * (yy + zz);
        r.At(0, 1) = 2.0f * (xy - wz);
        r.At(0, 2) = 2.0f * (xz + wy);

        r.At(1, 0) = 2.0f * (xy + wz);
        r.At(1, 1) = 1.0f - 2.0f * (xx + zz);
        r.At(1, 2) = 2.0f * (yz - wx);

        r.At(2, 0) = 2.0f * (xz - wy);
        r.At(2, 1) = 2.0f * (yz + wx);
        r.At(2, 2) = 1.0f - 2.0f * (xx + yy);

        return r;
    }


    Quaternion Quaternion::Slerp(
        const Quaternion& a,
        const Quaternion& b,
        float t) noexcept
    {
        Quaternion q1 = a.Normalized();
        Quaternion q2 = b.Normalized();

        float dot =
            q1.X * q2.X + q1.Y * q2.Y +
            q1.Z * q2.Z + q1.W * q2.W;

        if (dot < 0.0f)
        {
            q2 = { -q2.X, -q2.Y, -q2.Z, -q2.W };
            dot = -dot;
        }

        dot = std::clamp(dot, -1.0f, 1.0f);

        if (dot > 0.9995f)
        {
            return Quaternion(
                q1.X + t * (q2.X - q1.X),
                q1.Y + t * (q2.Y - q1.Y),
                q1.Z + t * (q2.Z - q1.Z),
                q1.W + t * (q2.W - q1.W)
            ).Normalized();
        }

        const float angle = std::acos(dot);
        const float sinAngle = std::sin(angle);

        const float weightA = std::sin((1.0f - t) * angle) / sinAngle;
        const float weightB = std::sin(t * angle) / sinAngle;

        return {
            q1.X * weightA + q2.X * weightB,
            q1.Y * weightA + q2.Y * weightB,

            q1.Z * weightA + q2.Z * weightB,
            q1.W * weightA + q2.W * weightB
        };
    }
}







