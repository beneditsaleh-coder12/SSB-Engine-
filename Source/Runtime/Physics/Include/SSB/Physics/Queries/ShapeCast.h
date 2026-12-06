#pragma once

#include <SSB/Physics/PhysicsAPI.h>
#include <SSB/Physics/Collision/AABB.h>
#include <SSB/Physics/Queries/Ray.h>

#include <SSB/Physics/Queries/RaycastHit.h>

namespace SSB::Physics
{
    class SSB_PHYSICS_API ShapeCast
    {
    public:
        [[nodiscard]] static bool SphereCast(
            const Ray& ray,
            float radius,
            const AABB& target,
            float maxDistance,
            RaycastHit& hit
        ) noexcept;
    };
}
