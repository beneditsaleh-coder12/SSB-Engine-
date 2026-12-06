#include <SSB/Camera/Camera.h>

#include <algorithm>
#include <cmath>

namespace SSB
{
    Matrix4 CameraComponent::GetProjection(float aspectRatio) const noexcept
    {
        constexpr float degreesToRadians = 0.017453292519943295f;
        const float fov = std::clamp(FieldOfViewDegrees, 1.0f, 120.0f)
            * degreesToRadians;
        const float nearValue = std::max(NearPlane, 0.001f);
        const float farValue = std::max(FarPlane, nearValue + 0.001f);
        try
        {
            return Matrix4::Perspective(fov,
                std::max(aspectRatio, 0.001f), nearValue, farValue);
        }
        catch (...)
        {
            return Matrix4::Identity();
        }
    }
}
