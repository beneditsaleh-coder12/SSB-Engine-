#pragma once

#include "ViewportMath.h"

namespace SSB::Editor
{
    class EditorCamera
    {
    public:
        EditorCamera() = default;

        void SetPosition(const Vec3& position) noexcept;
        void SetTarget(const Vec3& target) noexcept;

        void SetPerspective(

            float fovDegrees,
            float aspectRatio,
            float nearPlane,
            float farPlane) noexcept;

        void SetAspectRatio(float aspectRatio) noexcept;

        void Rotate(float deltaYaw, float deltaPitch) noexcept;
        void Zoom(float amount) noexcept;

        [[nodiscard]]
        const Vec3& GetPosition() const noexcept;

        [[nodiscard]]
        const Vec3& GetTarget() const noexcept;

        [[nodiscard]]

        Mat4 GetViewMatrix() const noexcept;

        [[nodiscard]]
        Mat4 GetProjectionMatrix() const noexcept;

    private:
        void UpdatePositionFromAngles() noexcept;

    private:
        Vec3 m_Position{ 6.0f, 5.0f, 6.0f };
        Vec3 m_Target{ 0.0f, 0.0f, 0.0f };
        Vec3 m_Up{ 0.0f, 1.0f, 0.0f };

        float m_Yaw = -135.0f;
        float m_Pitch = 30.0f;
        float m_Distance = 10.0f;

        float m_Fov = 45.0f;
        float m_AspectRatio = 16.0f / 9.0f;

        float m_NearPlane = 0.1f;
        float m_FarPlane = 1000.0f;
    };
}
