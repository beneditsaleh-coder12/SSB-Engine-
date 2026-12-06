#include <SSB/Physics/Queries/ShapeCast.h>
#include <SSB/Physics/Queries/PhysicsQueries.h>

namespace SSB::Physics
{
    bool ShapeCast::SphereCast(
        const Ray& ray,
        float radius,
        const AABB& target,
        float maxDistance,
        RaycastHit& hit) noexcept
    {

        if (radius < 0.0f)
            return false;

        AABB expanded = target;
        expanded.Expand(radius);

        return PhysicsQueries::RaycastBox(
            ray,
            expanded.GetCenter(),
            expanded.GetExtents(),
            maxDistance,
            hit
        );
    }
}
