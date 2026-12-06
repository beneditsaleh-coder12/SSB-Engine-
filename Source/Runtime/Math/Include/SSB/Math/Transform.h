#pragma once

#include "MathAPI.h"
#include "Vector3.h"
#include "Quaternion.h"
#include "Matrix4.h"

namespace SSB
{
    class SSB_MATH_API Transform
    {
    public:
        Transform() = default;

        Vector3 Position = Vector3::Zero();
        Quaternion Rotation = Quaternion::Identity();
        Vector3 Scale = Vector3::One();

        Matrix4 GetMatrix() const noexcept;

        Vector3 TransformPoint(const Vector3& point) const noexcept;

        Vector3 GetForward() const noexcept;
        Vector3 GetRight() const noexcept;
        Vector3 GetUp() const noexcept;
    };
}
