#pragma once

#include <cmath>

namespace SSB::Editor
{
    struct Vec3
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;

        constexpr Vec3() = default;

        constexpr Vec3(float xValue, float yValue, float zValue)
            : x(xValue), y(yValue), z(zValue)
        {
        }

        constexpr Vec3 operator+(const Vec3& other) const noexcept
        {
            return { x + other.x, y + other.y, z + other.z };
        }

        constexpr Vec3 operator-(const Vec3& other) const noexcept
        {
            return { x - other.x, y - other.y, z - other.z };
        }

        constexpr Vec3 operator*(float scalar) const noexcept
        {
            return { x * scalar, y * scalar, z * scalar };
        }

        constexpr Vec3 operator/(float scalar) const noexcept
        {
            return { x / scalar, y / scalar, z / scalar };
        }

        Vec3& operator+=(const Vec3& other) noexcept
        {
            x += other.x;
            y += other.y;
            z += other.z;
            return *this;
        }
    };

    inline float Dot(const Vec3& a, const Vec3& b) noexcept
    {
        return a.x * b.x + a.y * b.y + a.z * b.z;

    }

    inline Vec3 Cross(const Vec3& a, const Vec3& b) noexcept
    {
        return {
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        };
    }

    inline float Length(const Vec3& vector) noexcept
    {
        return std::sqrt(Dot(vector, vector));
    }

    inline Vec3 Normalize(const Vec3& vector) noexcept
    {

        const float length = Length(vector);

        if (length <= 0.000001f)
            return {};

        return vector / length;
    }

    struct Mat4
    {
        float elements[16]{};

        static Mat4 Identity() noexcept
        {
            Mat4 result{};

            result.elements[0] = 1.0f;
            result.elements[5] = 1.0f;
            result.elements[10] = 1.0f;
            result.elements[15] = 1.0f;

            return result;
        }

        static Mat4 Perspective(
            float fovRadians,
            float aspectRatio,
            float nearPlane,
            float farPlane) noexcept
        {
            Mat4 result{};

            if (aspectRatio <= 0.0f ||
                nearPlane <= 0.0f ||
                farPlane <= nearPlane)
            {
                return Identity();
            }

            const float tangent = std::tan(fovRadians * 0.5f);

            if (tangent <= 0.000001f)
                return Identity();

            const float scale = 1.0f / tangent;

            result.elements[0] = scale / aspectRatio;
            result.elements[5] = scale;
            result.elements[10] =
                -(farPlane + nearPlane) / (farPlane - nearPlane);
            result.elements[11] = -1.0f;
            result.elements[14] =
                -(2.0f * farPlane * nearPlane) / (farPlane - nearPlane);

            return result;
        }

        static Mat4 LookAt(
            const Vec3& eye,

            const Vec3& target,
            const Vec3& up) noexcept
        {
            const Vec3 forward = Normalize(target - eye);
            const Vec3 right = Normalize(Cross(forward, up));
            const Vec3 correctedUp = Cross(right, forward);

            Mat4 result = Identity();

            result.elements[0] = right.x;
            result.elements[1] = correctedUp.x;
            result.elements[2] = -forward.x;

            result.elements[4] = right.y;
            result.elements[5] = correctedUp.y;
            result.elements[6] = -forward.y;

            result.elements[8] = right.z;

            result.elements[9] = correctedUp.z;
            result.elements[10] = -forward.z;

            result.elements[12] = -Dot(right, eye);
            result.elements[13] = -Dot(correctedUp, eye);
            result.elements[14] = Dot(forward, eye);

            return result;
        }
    };
}
