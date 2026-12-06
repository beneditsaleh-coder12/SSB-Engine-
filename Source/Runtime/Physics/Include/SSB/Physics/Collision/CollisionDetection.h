#pragma once

#include "../PhysicsAPI.h"
#include "../Math/Vector2.h"
#include "../Math/Vector3.h"
#include "../Shapes/SphereShape.h"
#include "../Shapes/BoxShape.h"
#include "../Shapes/CircleShape2D.h"
#include "../Shapes/BoxShape2D.h"

namespace SSB::Physics
{
    struct Contact2D
    {
        Vector2 Normal{};
        Vector2 Point{};
        float Penetration{};

        bool IsColliding{};
    };

    struct Contact3D
    {
        Vector3 Normal{};
        Vector3 Point{};
        float Penetration{};
        bool IsColliding{};
    };

    class SSB_PHYSICS_API CollisionDetection
    {
    public:
        static Contact2D CircleCircle(
            const Vector2& positionA,
            const CircleShape2D& shapeA,
            const Vector2& positionB,
            const CircleShape2D& shapeB);

        static Contact2D BoxBox2D(
            const Vector2& positionA,
            const BoxShape2D& shapeA,
            const Vector2& positionB,
            const BoxShape2D& shapeB);

        static Contact2D CircleBox2D(
            const Vector2& circlePosition,
            const CircleShape2D& circle,
            const Vector2& boxPosition,
            const BoxShape2D& box);

        static Contact3D SphereSphere(
            const Vector3& positionA,
            const SphereShape& shapeA,
            const Vector3& positionB,
            const SphereShape& shapeB);

        static Contact3D BoxBox(
            const Vector3& positionA,
            const BoxShape& shapeA,

            const Vector3& positionB,
            const BoxShape& shapeB);

        static Contact3D SphereBox(
            const Vector3& spherePosition,
            const SphereShape& sphere,
            const Vector3& boxPosition,
            const BoxShape& box);
    };
}
