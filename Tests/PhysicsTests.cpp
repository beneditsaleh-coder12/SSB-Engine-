#include <SSB/Physics/Bodies/Rigidbody.h>
#include <SSB/Physics/Collision/CollisionDetection.h>
#include <SSB/Physics/Shapes/SphereShape.h>

#include <cassert>
#include <cmath>

using namespace SSB::Physics;

int main()
{
    // Test Rigidbody
    Rigidbody body{ RigidbodyType::Dynamic };

    body.SetMass(2.0f);
    assert(std::abs(body.GetInverseMass() -

        0.5f) < 0.001f);

    body.SetPosition({ 0.0f, 5.0f, 0.0f });
    assert(std::abs(body.GetPosition().y - 5.0f) < 0.001f);

    // Test collision sphere-sphere
    SphereShape sphereA{ 1.0f };
    SphereShape sphereB{ 1.0f };

    const Contact3D contact =
        CollisionDetection::SphereSphere(
            { 0.0f, 0.0f, 0.0f },
            sphereA,
            { 1.5f, 0.0f, 0.0f },
            sphereB
        );

    assert(contact.IsColliding);
    assert(contact.Penetration > 0.0f);

    // Test absence de collision
    const Contact3D noContact =
        CollisionDetection::SphereSphere(
            { 0.0f, 0.0f, 0.0f },
            sphereA,
            { 5.0f, 0.0f, 0.0f },
            sphereB
        );

    assert(!noContact.IsColliding);

    return 0;
}
