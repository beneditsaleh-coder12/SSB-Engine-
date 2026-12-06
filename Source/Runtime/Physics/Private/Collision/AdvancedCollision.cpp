#include <SSB/Physics/Collision/AdvancedCollision.h>

#include <algorithm>
#include <limits>

namespace SSB::Physics
{
    namespace
    {
        Vector3 ClosestPointOnSegment(
            const Vector3& point,
            const Vector3& a,
            const Vector3& b)
        {
            const Vector3 ab = b - a;
            const float denominator = ab.Dot(ab);

            if (denominator <= 0.000001f)
                return a;


            const float t = std::clamp(
                (point - a).Dot(ab) / denominator,
                0.0f,
                1.0f
            );

            return a + ab * t;
        }

        Vector3 ClosestPointOnTriangle(
            const Vector3& p,
            const Vector3& a,
            const Vector3& b,
            const Vector3& c)
        {
            const Vector3 ab = b - a;
            const Vector3 ac = c - a;
            const Vector3 ap = p - a;

            const float d1 = ab.Dot(ap);

            const float d2 = ac.Dot(ap);

            if (d1 <= 0.0f && d2 <= 0.0f)
                return a;

            const Vector3 bp = p - b;
            const float d3 = ab.Dot(bp);
            const float d4 = ac.Dot(bp);

            if (d3 >= 0.0f && d4 <= d3)
                return b;

            const float vc = d1 * d4 - d3 * d2;

            if (vc <= 0.0f && d1 >= 0.0f && d3 <= 0.0f)
                return a + ab * (d1 / (d1 - d3));

            const Vector3 cp = p - c;
            const float d5 = ab.Dot(cp);
            const float d6 = ac.Dot(cp);


            if (d6 >= 0.0f && d5 <= d6)
                return c;

            const float vb = d5 * d2 - d1 * d6;

            if (vb <= 0.0f && d2 >= 0.0f && d6 <= 0.0f)
                return a + ac * (d2 / (d2 - d6));

            const float va = d3 * d6 - d5 * d4;

            if (va <= 0.0f && (d4 - d3) >= 0.0f &&
                (d5 - d6) >= 0.0f)
            {
                return b + (c - b) *
                    ((d4 - d3) / ((d4 - d3) + (d5 - d6)));
            }

            const float denominator = 1.0f / (va

                + vb + vc);
            const float v = vb * denominator;
            const float w = vc * denominator;

            return a + ab * v + ac * w;
        }
    }

    Contact3D AdvancedCollision::CapsuleSphere(
        const Vector3& capsulePosition,
        const CapsuleShape& capsule,
        const Vector3& spherePosition,
        const SphereShape& sphere)
    {
        const float halfSegment = capsule.GetCylinderHeight() * 0.5f;

        const Vector3 a = capsulePosition + Vector3{ 0.0f, -halfSegment, 0.0f };
        const Vector3 b = capsulePosition +

            Vector3{ 0.0f, halfSegment, 0.0f };

        const Vector3 closest = ClosestPointOnSegment(spherePosition, a, b);
        const Vector3 delta = spherePosition - closest;

        const float distance = delta.Length();
        const float combinedRadius = capsule.Radius + sphere.Radius;

        Contact3D contact{};

        if (distance >= combinedRadius)
            return contact;

        contact.IsColliding = true;
        contact.Normal = delta.Normalized();
        contact.Point = closest + contact.Normal * capsule.Radius;

        contact.Penetration = combinedRadius - distance;

        return contact;
    }

    Contact3D AdvancedCollision::CylinderSphere(
        const Vector3& cylinderPosition,
        const CylinderShape& cylinder,
        const Vector3& spherePosition,
        const SphereShape& sphere)
    {
        const Vector3 local = spherePosition - cylinderPosition;

        const float halfHeight = cylinder.Height * 0.5f;
        const float clampedY = std::clamp(local.y, -halfHeight, halfHeight);

        const float radialLength = Vector3{ local.x, 0.0f, local.z }.Length();

        Vector3 closest = cylinderPosition +
            Vector3{ local.x, clampedY, local.z };

        if (radialLength > cylinder.Radius && radialLength > 0.0f)
        {
            const float scale = cylinder.Radius / radialLength;
            closest.x = cylinderPosition.x + local.x * scale;
            closest.z = cylinderPosition.z + local.z * scale;
        }

        const Vector3 delta = spherePosition - closest;
        const float distance = delta.Length();

        Contact3D contact{};

        if (distance >= sphere.Radius)
            return contact;

        contact.IsColliding = true;
        contact.Normal = delta.Normalized();
        contact.Point = closest;
        contact.Penetration = sphere.Radius - distance;

        return contact;
    }

    Contact3D AdvancedCollision::MeshSphere(
        const Vector3& meshPosition,
        const TriangleMeshShape& mesh,
        const Vector3& spherePosition,
        const SphereShape& sphere)
    {

        Contact3D best{};
        float minimumDistance = std::numeric_limits<float>::max();

        if (!mesh.IsValid())
            return best;

        const auto& vertices = mesh.GetVertices();
        const auto& triangles = mesh.GetTriangles();

        for (const Triangle& triangle : triangles)
        {
            const Vector3 a = meshPosition + vertices[triangle.A];
            const Vector3 b = meshPosition + vertices[triangle.B];
            const Vector3 c = meshPosition + vertices[triangle.C];

            const Vector3 closest = ClosestPointOnTriangle(spherePosition, a, b, c);

            const Vector3 delta = spherePosition - closest;
            const float distance = delta.Length();

            if (distance >= sphere.Radius || distance >= minimumDistance)
                continue;

            minimumDistance = distance;

            best.IsColliding = true;
            best.Normal = delta.Normalized();
            best.Point = closest;
            best.Penetration = sphere.Radius - distance;
        }


        return best;
    }
}
