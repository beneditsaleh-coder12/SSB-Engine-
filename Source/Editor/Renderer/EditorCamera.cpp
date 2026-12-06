#include "EditorCamera.h"

#include <algorithm>
#include <cmath>

namespace SSB::Editor
{
    namespace
    {
        constexpr float PI = 3.14159265358979323846f;

        float ToRadians(float degrees) noexcept
        {
            return degrees * (PI / 180.0f);
        }
    }

    void EditorCamera::SetPosition(const Vec3& position) noexcept
    {
        m_Position = position;
        m_Distance = Length(m_Position - m_Target);

        if (m_Distance > 0.0001f)
        {
            const Vec3 direction = Normalize(m_Position - m_Target);

            m_Pitch = std::asin(direction.y) * (180.0f / PI);
            m_Yaw = std::atan2(direction.z, direction.x) * (180.0f / PI);
        }
    }

    void EditorCamera::SetTarget(const Vec3& target) noexcept

    {
        m_Target = target;
        UpdatePositionFromAngles();
    }

    void EditorCamera::SetPerspective(
        float fovDegrees,
        float aspectRatio,
        float nearPlane,
        float farPlane) noexcept
    {
        m_Fov = std::clamp(fovDegrees, 1.0f, 120.0f);
        m_AspectRatio = std::max(aspectRatio, 0.001f);
        m_NearPlane = std::max(nearPlane, 0.001f);
        m_FarPlane = std::max(farPlane, m_NearPlane + 0.001f);
    }

    void EditorCamera::SetAspectRatio(float aspectRatio) noexcept
    {
        if (aspectRatio > 0.0f)
            m_AspectRatio = aspectRatio;
    }

    void EditorCamera::Rotate(float deltaYaw, float deltaPitch) noexcept
    {
        m_Yaw += deltaYaw;
        m_Pitch = std::clamp(m_Pitch + deltaPitch, -89.0f, 89.0f);

        UpdatePositionFromAngles();
    }

    void EditorCamera::Zoom(float amount) noexcept
    {
        m_Distance = std::clamp(

            m_Distance - amount,
            1.0f,
            100.0f
        );

        UpdatePositionFromAngles();
    }

    const Vec3& EditorCamera::GetPosition() const noexcept
    {
        return m_Position;
    }

    const Vec3& EditorCamera::GetTarget() const noexcept
    {
        return m_Target;
    }

    Mat4 EditorCamera::GetViewMatrix() const noexcept
    {
        return Mat4::LookAt(m_Position, m_Target, m_Up);
    }

    Mat4 EditorCamera::GetProjectionMatrix() const noexcept
    {
        return Mat4::Perspective(
            ToRadians(m_Fov),
            m_AspectRatio,
            m_NearPlane,
            m_FarPlane
        );
    }

    void EditorCamera::UpdatePositionFromAngles(

    ) noexcept
    {
        const float yaw = ToRadians(m_Yaw);
        const float pitch = ToRadians(m_Pitch);

        const float cosPitch = std::cos(pitch);

        const Vec3 direction{
            cosPitch * std::cos(yaw),
            std::sin(pitch),
            cosPitch * std::sin(yaw)
        };

        m_Position = m_Target + direction * m_Distance;
    }
}
