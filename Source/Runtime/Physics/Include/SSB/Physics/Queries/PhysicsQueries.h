#pragma once


#include <SSB/Physics/PhysicsAPI.h>
#include <SSB/Physics/Queries/Ray.h>
#include <SSB/Physics/Queries/RaycastHit.h>
#include <SSB/Physics/Collision/Collider.h>

namespace SSB::Physics
{
    class SSB_PHYSICS_API PhysicsQueries
    {
    public:
        [[nodiscard]] static bool RaycastSphere(
            const Ray& ray,
            const Vector3& center,
            float radius,
            float maxDistance,
            RaycastHit& hit,
            Collider* collider = nullptr

        ) noexcept;

        [[nodiscard]] static bool RaycastBox(
            const Ray& ray,
            const Vector3& center,
            const Vector3& halfExtents,
            float maxDistance,
            RaycastHit& hit,
            Collider* collider = nullptr
        ) noexcept;
    };
}
