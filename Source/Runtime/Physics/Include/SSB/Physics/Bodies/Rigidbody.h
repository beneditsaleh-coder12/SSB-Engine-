#pragma once

#include "../PhysicsAPI.h"
#include "../Math/Vector3.h"

#include <cstdint>

namespace SSB::Physics
{
    enum class RigidbodyType : std::uint8_t
    {
        Static,
        Dynamic,
        Kinematic
    };

    class SSB_PHYSICS_API Rigidbody
    {
    public:
        explicit Rigidbody(RigidbodyType type = RigidbodyType::Dynamic);

        void SetType(RigidbodyType type);
        [[nodiscard]] RigidbodyType GetType() const;

        void SetMass(float mass);
        [[nodiscard]] float GetMass() const;
        [[nodiscard]] float GetInverseMass() const;

        void SetGravityScale(float scale) noexcept;
        [[nodiscard]] float GetGravityScale() const noexcept;
        void SetLinearDamping(float damping) noexcept;
        [[nodiscard]] float GetLinearDamping() const noexcept;

        void SetPosition(const Vector3& position);
        [[nodiscard]] const Vector3& GetPosition() const;

        void SetVelocity(const Vector3& velocity);
        [[nodiscard]] const Vector3& GetVelocity() const;

        void ApplyForce(const Vector3& force);
        void ApplyImpulse(const Vector3& impulse);

        void ClearForces();


    private:
        RigidbodyType m_type{ RigidbodyType::Dynamic };

        Vector3 m_position{};
        Vector3 m_velocity{};
        Vector3 m_accumulatedForce{};

        float m_mass{ 1.0f };
        float m_gravityScale{ 1.0f };
        float m_linearDamping{ 0.0f };

        friend class PhysicsWorld;
    };
}
