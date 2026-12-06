#include "../Include/SSB/Math/Intersections.h"

#include <algorithm>
#include <cmath>

namespace SSB

{
    bool Intersections::SphereSphere(
        const Sphere& a,
        const Sphere& b) noexcept
    {
        const float radius = a.Radius + b.Radius;

        return (a.Center - b.Center).LengthSquared()
            <= radius * radius;
    }

    bool Intersections::AABBAABB(
        const AABB& a,
        const AABB& b) noexcept
    {
        if (!a.IsValid() || !b.IsValid())
            return false;

        return a.Min.X <= b.Max.X && a.Max.X

            >= b.Min.X &&
            a.Min.Y <= b.Max.Y && a.Max.Y >= b.Min.Y &&
            a.Min.Z <= b.Max.Z && a.Max.Z >= b.Min.Z;
    }

    bool Intersections::SphereAABB(
        const Sphere& sphere,
        const AABB& box) noexcept
    {
        if (!box.IsValid())
            return false;

        const Vector3 closest{
            std::clamp(sphere.Center.X, box.Min.X, box.Max.X),
            std::clamp(sphere.Center.Y, box.Min.Y, box.Max.Y),
            std::clamp(sphere.Center.Z, box.Min.Z, box.Max.Z)

        };

        return (closest - sphere.Center).LengthSquared()
            <= sphere.Radius * sphere.Radius;
    }

    bool Intersections::RayPlane(
        const Ray& ray,
        const Plane& plane,
        float& distance) noexcept
    {
        const float denominator =
            Vector3::Dot(plane.Normal, ray.Direction);

        if (std::abs(denominator) < 1.0e-6f)
            return false;

        const float t =
            -plane.SignedDistance(ray.Origin) /

            denominator;

        if (t < 0.0f)
            return false;

        distance = t;
        return true;
    }

    bool Intersections::RaySphere(
        const Ray& ray,
        const Sphere& sphere,
        float& distance) noexcept
    {
        const Vector3 offset = ray.Origin - sphere.Center;

        const float a = Vector3::Dot(
            ray.Direction, ray.Direction
        );

        if (a < 1.0e-12f)
            return false;

        const float b = 2.0f * Vector3::Dot(
            offset, ray.Direction
        );

        const float c =
            Vector3::Dot(offset, offset)
            - sphere.Radius * sphere.Radius;

        const float discriminant = b * b - 4.0f * a * c;

        if (discriminant < 0.0f)
            return false;

        const float root = std::sqrt(discriminant);

        const float t1 = (-b - root) / (2.0f * a);

        const float t2 = (-b + root) / (2.0f * a);

        if (t1 >= 0.0f)
            distance = t1;
        else if (t2 >= 0.0f)
            distance = t2;
        else
            return false;

        return true;
    }

    bool Intersections::RayAABB(
        const Ray& ray,
        const AABB& box,
        float& distance) noexcept
    {
        if (!box.IsValid())
            return false;

        float tMin = 0.0f;

        float tMax = 1.0e30f;

        const float origin[3] = {
            ray.Origin.X, ray.Origin.Y, ray.Origin.Z
        };

        const float direction[3] = {
            ray.Direction.X, ray.Direction.Y, ray.Direction.Z
        };

        const float minimum[3] = {
            box.Min.X, box.Min.Y, box.Min.Z
        };

        const float maximum[3] = {
            box.Max.X, box.Max.Y, box.Max.Z
        };

        for (int i = 0; i < 3; ++i)
        {

            if (std::abs(direction[i]) < 1.0e-8f)
            {
                if (origin[i] < minimum[i] ||
                    origin[i] > maximum[i])
                    return false;

                continue;
            }

            float t1 = (minimum[i] - origin[i]) / direction[i];
            float t2 = (maximum[i] - origin[i]) / direction[i];

            if (t1 > t2)
                std::swap(t1, t2);

            tMin = std::max(tMin, t1);
            tMax = std::min(tMax, t2);

            if (tMin > tMax)

                return false;
        }

        distance = tMin;
        return true;
    }
}
