#include"../../Include/SSB/Physics/Collision/CollisionDetection.h"

#include <algorithm>
#include <cmath>

namespace SSB::Physics
{
    namespace
    {
        float Clamp(float value, float minimum, float maximum)
        {
            return std::clamp(value, minimum, maximum);
        }
    }

    Contact2D

        CollisionDetection::CircleCircle(
            const Vector2& positionA,
            const CircleShape2D& shapeA,
            const Vector2& positionB,
            const CircleShape2D& shapeB)
    {
        Contact2D contact{};

        const Vector2 difference = positionB - positionA;
        const float distanceSquared = difference.Dot(difference);
        const float radiusSum = shapeA.Radius + shapeB.Radius;

        if (distanceSquared > radiusSum * radiusSum)
            return contact;

        const float distance = std::sqrt(distanceSquared);


        contact.Normal = distance > 0.0001f
            ? difference / distance
            : Vector2{ 1.0f, 0.0f };

        contact.Penetration = radiusSum - distance;
        contact.Point = positionA + contact.Normal *
            (shapeA.Radius - contact.Penetration * 0.5f);

        contact.IsColliding = true;

        return contact;
    }

    Contact2D CollisionDetection::BoxBox2D(
        const Vector2& positionA,
        const BoxShape2D& shapeA,

        const Vector2& positionB,
        const BoxShape2D& shapeB)
    {
        Contact2D contact{};

        const Vector2 difference = positionB - positionA;

        const float overlapX =
            shapeA.HalfExtents.x + shapeB.HalfExtents.x
            - std::abs(difference.x);

        const float overlapY =
            shapeA.HalfExtents.y + shapeB.HalfExtents.y
            - std::abs(difference.y);

        if (overlapX < 0.0f || overlapY < 0.0f)
            return contact;

        if (overlapX < overlapY)
        {
            contact.Normal = {
                difference.x >= 0.0f ? 1.0f : -1.0f,
                0.0f
            };
            contact.Penetration = overlapX;
        }
        else
        {
            contact.Normal = {
                0.0f,
                difference.y >= 0.0f ? 1.0f : -1.0f
            };
            contact.Penetration = overlapY;
        }

        contact.Point = (positionA + positionB) * 0.5f;
        contact.IsColliding = true;

        return contact;
    }

    Contact2D CollisionDetection::CircleBox2D(
        const Vector2& circlePosition,
        const CircleShape2D& circle,
        const Vector2& boxPosition,
        const BoxShape2D& box)
    {
        Contact2D contact{};

        const Vector2 local = circlePosition - boxPosition;

        const Vector2 closest{
            Clamp(local.x, -box.HalfExtents.x, box.HalfExtents.x),
            Clamp(local.y, -box.HalfExtents.y, box.HalfExtents.y)
        };


        const Vector2 difference = local - closest;
        const float distanceSquared = difference.Dot(difference);

        if (distanceSquared > circle.Radius * circle.Radius)
            return contact;

        const float distance = std::sqrt(distanceSquared);

        if (distance > 0.0001f)
        {
            contact.Normal = difference / distance;
            contact.Penetration = circle.Radius - distance;
        }
        else

        {
            const float depthX = box.HalfExtents.x - std::abs(local.x);
            const float depthY = box.HalfExtents.y - std::abs(local.y);

            if (depthX < depthY)
            {
                contact.Normal = {
                    local.x >= 0.0f ? 1.0f : -1.0f, 0.0f
                };
                contact.Penetration = circle.Radius + depthX;
            }
            else
            {
                contact.Normal = {
                    0.0f, local.y >= 0.0f ? 1.0f : -1.0f
                };
                contact.Penetration = circle.Radius + depthY;

            }
        }

        contact.Point = boxPosition + closest;
        contact.IsColliding = true;

        return contact;
    }

    Contact3D CollisionDetection::SphereSphere(
        const Vector3& positionA,
        const SphereShape& shapeA,
        const Vector3& positionB,
        const SphereShape& shapeB)
    {
        Contact3D contact{};

        const Vector3 difference = positionB - positionA;
        const float distanceSquared =

            difference.Dot(difference);
        const float radiusSum = shapeA.Radius + shapeB.Radius;

        if (distanceSquared > radiusSum * radiusSum)
            return contact;

        const float distance = std::sqrt(distanceSquared);

        contact.Normal = distance > 0.0001f
            ? difference / distance
            : Vector3{ 1.0f, 0.0f, 0.0f };

        contact.Penetration = radiusSum - distance;

        contact.Point = positionA + contact.Normal *
            (shapeA.Radius -

                contact.Penetration * 0.5f);

        contact.IsColliding = true;

        return contact;
    }

    Contact3D CollisionDetection::BoxBox(
        const Vector3& positionA,
        const BoxShape& shapeA,
        const Vector3& positionB,
        const BoxShape& shapeB)
    {
        Contact3D contact{};

        const Vector3 difference = positionB - positionA;

        const float overlapX =
            shapeA.HalfExtents.x + shapeB.HalfExtents.x

            - std::abs(difference.x);

        const float overlapY =
            shapeA.HalfExtents.y + shapeB.HalfExtents.y
            - std::abs(difference.y);

        const float overlapZ =
            shapeA.HalfExtents.z + shapeB.HalfExtents.z
            - std::abs(difference.z);

        if (overlapX < 0.0f ||
            overlapY < 0.0f ||
            overlapZ < 0.0f)
            return contact;

        if (overlapX <= overlapY && overlapX <= overlapZ)
        {
            contact.Normal = {

                difference.x >= 0.0f ? 1.0f : -1.0f, 0.0f, 0.0f
            };
            contact.Penetration = overlapX;
        }
        else if (overlapY <= overlapZ)
        {
            contact.Normal = {
                0.0f, difference.y >= 0.0f ? 1.0f : -1.0f, 0.0f
            };
            contact.Penetration = overlapY;
        }
        else
        {
            contact.Normal = {
                0.0f, 0.0f, difference.z >= 0.0f ? 1.0f : -1.0f
            };
            contact.Penetration = overlapZ;
        }


        contact.Point = (positionA + positionB) * 0.5f;
        contact.IsColliding = true;

        return contact;
    }

    Contact3D CollisionDetection::SphereBox(
        const Vector3& spherePosition,
        const SphereShape& sphere,
        const Vector3& boxPosition,
        const BoxShape& box)
    {
        Contact3D contact{};

        const Vector3 local = spherePosition - boxPosition;

        const Vector3 closest{

            Clamp(local.x, -box.HalfExtents.x, box.HalfExtents.x),
            Clamp(local.y, -box.HalfExtents.y, box.HalfExtents.y),
            Clamp(local.z, -box.HalfExtents.z, box.HalfExtents.z)
        };

        const Vector3 difference = local - closest;
        const float distanceSquared = difference.Dot(difference);

        if (distanceSquared > sphere.Radius * sphere.Radius)
            return contact;

        const float distance = std::sqrt(distanceSquared);

        if (distance > 0.0001f)

        {
            contact.Normal = difference / distance;
            contact.Penetration = sphere.Radius - distance;
        }
        else
        {
            const float depthX = box.HalfExtents.x - std::abs(local.x);
            const float depthY = box.HalfExtents.y - std::abs(local.y);
            const float depthZ = box.HalfExtents.z - std::abs(local.z);

            if (depthX <= depthY && depthX <= depthZ)
            {
                contact.Normal = {
                    local.x >= 0.0f ? 1.0f : -1.0f, 0.0f, 0.0f

                };
                contact.Penetration = sphere.Radius + depthX;
            }
            else if (depthY <= depthZ)
            {
                contact.Normal = {
                    0.0f, local.y >= 0.0f ? 1.0f : -1.0f, 0.0f
                };
                contact.Penetration = sphere.Radius + depthY;
            }
            else
            {
                contact.Normal = {
                    0.0f, 0.0f, local.z >= 0.0f ? 1.0f : -1.0f
                };
                contact.Penetration = sphere.Radius + depthZ;

            }
        }

        contact.Point = boxPosition + closest;
        contact.IsColliding = true;

        return contact;
    }
}
