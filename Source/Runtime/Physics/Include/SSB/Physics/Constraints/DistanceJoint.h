#pragma once

#include <SSB/Physics/PhysicsAPI.h>
#include <SSB/Physics/Bodies/Rigidbody.h>

namespace SSB::Physics
{
    class SSB_PHYSICS_API DistanceJoint
    {
    public:

        DistanceJoint(Rigidbody& a, Rigidbody& b, float distance);

        void SetDistance(float distance) noexcept;
        [[nodiscard]] float GetDistance() const noexcept;

        void Solve() noexcept;

    private:
        Rigidbody* m_a{};
        Rigidbody* m_b{};
        float m_distance{ 1.0f };
    };
}
