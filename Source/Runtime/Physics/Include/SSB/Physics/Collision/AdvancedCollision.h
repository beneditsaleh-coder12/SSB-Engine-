#pragma once

#include <SSB/Physics/PhysicsAPI.h>
#include <SSB/Physics/Collision/CollisionDetection.h>
#include <SSB/Physics/Shapes/CapsuleShape.h>
#include <SSB/Physics/Shapes/CylinderShape.h>
#include <SSB/Physics/Shapes/TriangleMeshShape.h>

namespace SSB::Physics
{
    class SSB_PHYSICS_API

        AdvancedCollision
    {
    public:
        static Contact3D CapsuleSphere(
            const Vector3& capsulePosition,
            const CapsuleShape& capsule,
            const Vector3& spherePosition,
            const SphereShape& sphere
        );

        static Contact3D CylinderSphere(
            const Vector3& cylinderPosition,
            const CylinderShape& cylinder,
            const Vector3& spherePosition,
            const SphereShape& sphere
        );

        static Contact3D MeshSphere(
            const Vector3& meshPosition,
            const TriangleMeshShape& mesh,
            const Vector3& spherePosition,

            const SphereShape& sphere
        );
    };
}
