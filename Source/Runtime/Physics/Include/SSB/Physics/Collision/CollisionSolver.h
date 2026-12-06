#pragma once

#include <SSB/Physics/PhysicsAPI.h>
#include <SSB/Physics/Bodies/Rigidbody.h>
#include <SSB/Physics/Collision/CollisionDetection.h>
#include <SSB/Physics/PhysicsMaterial.h>

namespace SSB::Physics
{
    class SSB_PHYSICS_API CollisionSolver
    {
    public:
        static void Resolve(
            Rigidbody& bodyA,
            Rigidbody& bodyB,
            const Contact3D& contact,
            const PhysicsMaterial& materialA,
            const PhysicsMaterial& materialB);

        static void Resolve2D(
            Rigidbody& bodyA,
            Rigidbody& bodyB,
            const Contact2D& contact,
            const PhysicsMaterial& materialA,
            const PhysicsMaterial& materialB);
    };
}
