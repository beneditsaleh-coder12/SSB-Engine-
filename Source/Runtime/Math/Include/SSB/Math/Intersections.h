#pragma once

#include "MathAPI.h"
#include "Ray.h"
#include "Plane.h"
#include "Sphere.h"
#include "AABB.h"

namespace SSB
{
    class SSB_MATH_API Intersections
    {
    public:
        static bool SphereSphere(
            const Sphere& a,
            const Sphere& b
        ) noexcept;

        static bool AABBAABB(

            const AABB& a,
            const AABB& b
        ) noexcept;

        static bool SphereAABB(
            const Sphere& sphere,
            const AABB& box
        ) noexcept;

        static bool RayPlane(
            const Ray& ray,
            const Plane& plane,
            float& distance
        ) noexcept;

        static bool RaySphere(
            const Ray& ray,
            const Sphere& sphere,
            float& distance
        ) noexcept;

        static bool RayAABB(
            const Ray& ray,
            const AABB& box,
            float& distance
        ) noexcept;
    };
}






