#pragma once

#include "CameraAPI.h"
#include "../../../../Math/Include/SSB/Math/Matrix4.h"

namespace SSB
{
    struct SSB_CAMERA_API CameraComponent
    {
        bool Enabled{ false };
        bool Primary{ false };
        float FieldOfViewDegrees{ 60.0f };
        float NearPlane{ 0.1f };
        float FarPlane{ 1000.0f };

        [[nodiscard]] Matrix4 GetProjection(float aspectRatio) const noexcept;
    };
}
