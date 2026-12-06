#include "../Include/SSB/Math/Transform.h"


namespace SSB
{
    Matrix4 Transform::GetMatrix() const noexcept
    {
        return Matrix4::Translation(Position)
            * Rotation.ToMatrix4()
            * Matrix4::Scale(Scale);
    }

    Vector3 Transform::TransformPoint(
        const Vector3& point) const noexcept
    {
        return GetMatrix().TransformPoint(point);
    }

    Vector3 Transform::GetForward() const noexcept
    {

        return Rotation.Rotate({ 0.0f, 0.0f, -1.0f });
    }

    Vector3 Transform::GetRight() const noexcept
    {
        return Rotation.Rotate({ 1.0f, 0.0f, 0.0f });
    }

    Vector3 Transform::GetUp() const noexcept
    {
        return Rotation.Rotate({ 0.0f, 1.0f, 0.0f });
    }
}






