#include <SSB/Physics/Collision/CollisionSolver.h>

#include <algorithm>
#include <cmath>

namespace SSB::Physics
{
    namespace
    {
        constexpr float LinearSlop = 0.005f;
        constexpr float PositionCorrection = 0.8f;

        float CombineRestitution(
            const PhysicsMaterial& a,
            const PhysicsMaterial& b)
        {
            return std::max(
                a.GetRestitution(),
                b.GetRestitution()
            );
        }

        float CombineFriction(
            const PhysicsMaterial& a,
            const PhysicsMaterial& b)
        {
            return std::sqrt(
                std::max(
                    0.0f,
                    a.GetDynamicFriction() * b.GetDynamicFriction()
                )

            );
        }


        void CorrectPosition(
            Rigidbody& a,
            Rigidbody& b,
            const Vector3& normal,
            float penetration,
            float inverseMassA,
            float inverseMassB)
        {

            const float totalInverseMass = inverseMassA + inverseMassB;

            if (totalInverseMass <= 0.0f)
                return;

            const float correctionMagnitude =
                std::max(penetration - LinearSlop, 0.0f)
                * PositionCorrection / totalInverseMass;

            const Vector3 correction = normal * correctionMagnitude;

            if (inverseMassA > 0.0f)
                a.SetPosition(a.GetPosition() - correction * inverseMassA);

            if (inverseMassB > 0.0f)
                b.SetPosition(b.GetPosition() +

                    correction * inverseMassB);
        }
    }

    void CollisionSolver::Resolve(
        Rigidbody& bodyA,
        Rigidbody& bodyB,
        const Contact3D& contact,
        const PhysicsMaterial& materialA,
        const PhysicsMaterial& materialB)
    {
        if (!contact.IsColliding)
            return;

        const float inverseMassA = bodyA.GetInverseMass();
        const float inverseMassB = bodyB.GetInverseMass();

        const float totalInverseMass = inverseMassA + inverseMassB;


        if (totalInverseMass <= 0.0f)
            return;

        Vector3 velocityA = bodyA.GetVelocity();
        Vector3 velocityB = bodyB.GetVelocity();

        const Vector3 relativeVelocity = velocityB - velocityA;
        const float velocityAlongNormal =
            relativeVelocity.Dot(contact.Normal);

        if (velocityAlongNormal < 0.0f)
        {
            const float restitution =
                CombineRestitution(materialA, materialB);

            const float impulseMagnitude =
                -(1.0f + restitution) * velocityAlongNormal
                / totalInverseMass;

            const Vector3 impulse =
                contact.Normal * impulseMagnitude;

            velocityA -= impulse * inverseMassA;
            velocityB += impulse * inverseMassB;

            // Calcul de la friction tangentielle.
            Vector3 tangent =
                relativeVelocity -
                contact.Normal * velocityAlongNormal;

            const float tangentLength = tangent.Length();


            if (tangentLength > 0.0001f)
            {
                tangent = tangent / tangentLength;

                float frictionImpulse =
                    -relativeVelocity.Dot(tangent)
                    / totalInverseMass;

                const float friction = CombineFriction(
                    materialA, materialB);

                frictionImpulse = std::clamp(
                    frictionImpulse,
                    -impulseMagnitude * friction,
                    impulseMagnitude * friction
                );

                const Vector3 frictionVector =

                    tangent * frictionImpulse;

                velocityA -= frictionVector * inverseMassA;
                velocityB += frictionVector * inverseMassB;
            }

            bodyA.SetVelocity(velocityA);
            bodyB.SetVelocity(velocityB);
        }

        CorrectPosition(
            bodyA,
            bodyB,
            contact.Normal,
            contact.Penetration,
            inverseMassA,
            inverseMassB
        );
    }


    void CollisionSolver::Resolve2D(
        Rigidbody& bodyA,
        Rigidbody& bodyB,
        const Contact2D& contact,
        const PhysicsMaterial& materialA,
        const PhysicsMaterial& materialB)
    {
        if (!contact.IsColliding)
            return;

        const float inverseMassA = bodyA.GetInverseMass();
        const float inverseMassB = bodyB.GetInverseMass();

        const float totalInverseMass = inverseMassA + inverseMassB;

        if (totalInverseMass <= 0.0f)
            return;


        Vector3 velocityA = bodyA.GetVelocity();
        Vector3 velocityB = bodyB.GetVelocity();

        const Vector2 velocityA2D{
            velocityA.x, velocityA.y
        };

        const Vector2 velocityB2D{
            velocityB.x, velocityB.y
        };

        const Vector2 relativeVelocity =
            velocityB2D - velocityA2D;

        const float velocityAlongNormal =
            relativeVelocity.Dot(contact.Normal);

        if (velocityAlongNormal < 0.0f)
        {
            const float restitution =
                CombineRestitution(materialA, materialB);

            const float impulseMagnitude =
                -(1.0f + restitution) * velocityAlongNormal
                / totalInverseMass;

            const Vector2 impulse =
                contact.Normal * impulseMagnitude;

            velocityA.x -= impulse.x * inverseMassA;
            velocityA.y -= impulse.y * inverseMassA;

            velocityB.x += impulse.x *

                inverseMassB;
            velocityB.y += impulse.y * inverseMassB;

            Vector2 tangent =
                relativeVelocity -
                contact.Normal * velocityAlongNormal;

            const float tangentLength = tangent.Length();

            if (tangentLength > 0.0001f)
            {
                tangent = tangent / tangentLength;

                float frictionImpulse =
                    -relativeVelocity.Dot(tangent)
                    / totalInverseMass;

                const float friction = CombineFriction(
                    materialA, materialB);

                frictionImpulse = std::clamp(
                    frictionImpulse,
                    -impulseMagnitude * friction,
                    impulseMagnitude * friction
                );

                const Vector2 frictionVector =
                    tangent * frictionImpulse;

                velocityA.x -= frictionVector.x * inverseMassA;
                velocityA.y -= frictionVector.y * inverseMassA;

                velocityB.x += frictionVector.x * inverseMassB;
                velocityB.y += frictionVector.y *

                    inverseMassB;
            }

            bodyA.SetVelocity(velocityA);
            bodyB.SetVelocity(velocityB);
        }

        const Vector3 normal{
            contact.Normal.x,
            contact.Normal.y,
            0.0f
        };

        CorrectPosition(
            bodyA,
            bodyB,
            normal,
            contact.Penetration,
            inverseMassA,
            inverseMassB
        );

    }
}
