#pragma once

#include <SSB/Physics/Math/Vector3.h>

namespace SSB::Physics
{
    class Collider;

    struct RaycastHit
    {
        bool Hit{ false };
        float Distance{};

        Vector3 Point{};
        Vector3 Normal{};

        Collider* HitCollider{ nullptr };
    };

}
