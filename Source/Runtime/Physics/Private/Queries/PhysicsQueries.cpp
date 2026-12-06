#include <SSB/Physics/Queries/PhysicsQueries.h>

#include <algorithm>
#include <cmath>
#include <limits>

namespace SSB::Physics
{
    bool PhysicsQueries::RaycastSphere(
        const Ray& ray,
        const Vector3& center,
        float radius,
        float maxDistance,
        RaycastHit& hit,
        Collider* collider) noexcept
    {

        hit = {};

        if (radius <= 0.0f || maxDistance < 0.0f)
            return false;

        const Vector3 offset = ray.Origin - center;

        const float a = ray.Direction.Dot(ray.Direction);
        const float b = 2.0f * offset.Dot(ray.Direction);
        const float c = offset.Dot(offset) - radius * radius;

        const float discriminant = b * b - 4.0f * a * c;

        if (discriminant < 0.0f || a <= 0.0f)
            return false;

        const float root = std::sqrt(discriminant);

        float distance = (-b - root) / (2.0f * a);

        if (distance < 0.0f)
            distance = (-b + root) / (2.0f * a);

        if (distance < 0.0f || distance > maxDistance)
            return false;

        hit.Hit = true;
        hit.Distance = distance;
        hit.Point = ray.GetPoint(distance);
        hit.Normal = (hit.Point - center).Normalized();
        hit.HitCollider = collider;

        return true;
    }


    bool PhysicsQueries::RaycastBox(
        const Ray& ray,
        const Vector3& center,
        const Vector3& halfExtents,
        float maxDistance,
        RaycastHit& hit,
        Collider* collider) noexcept
    {
        hit = {};

        if (maxDistance < 0.0f)
            return false;

        const Vector3 minimum = center - halfExtents;
        const Vector3 maximum = center + halfExtents;

        float tMin = 0.0f;
        float tMax = maxDistance;


        Vector3 normal{};

        const float origins[3] = {
            ray.Origin.x, ray.Origin.y, ray.Origin.z
        };

        const float directions[3] = {
            ray.Direction.x, ray.Direction.y, ray.Direction.z
        };

        const float mins[3] = {
            minimum.x, minimum.y, minimum.z
        };

        const float maxs[3] = {
            maximum.x, maximum.y, maximum.z
        };

        for (int axis = 0; axis < 3; ++axis)
        {
            if (std::abs(directions[axis]) < 0.000001f)
            {
                if (origins[axis] < mins[axis] ||
                    origins[axis] > maxs[axis])
                {
                    return false;
                }

                continue;
            }

            float t1 = (mins[axis] - origins[axis]) / directions[axis];
            float t2 = (maxs[axis] - origins[axis]) / directions[axis];

            float sign = -1.0f;

            if (t1 > t2)
            {
                std::swap(t1, t2);
                sign = 1.0f;
            }

            if (t1 > tMin)
            {
                tMin = t1;
                normal = {};

                if (axis == 0) normal.x = sign;
                if (axis == 1) normal.y = sign;
                if (axis == 2) normal.z = sign;
            }

            tMax = std::min(tMax, t2);

            if (tMin > tMax)
                return false;
        }


        if (tMin > maxDistance)
            return false;

        hit.Hit = true;
        hit.Distance = tMin;
        hit.Point = ray.GetPoint(tMin);
        hit.Normal = normal;
        hit.HitCollider = collider;

        return true;
    }
}
