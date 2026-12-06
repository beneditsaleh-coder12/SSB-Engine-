#include "../../Include/SSB/Physics/Bodies/Rigidbody.h"

#include <algorithm>
#include <cmath>

namespace SSB::Physics
{
    Rigidbody::Rigidbody(RigidbodyType type)
        : m_type{ type }
    {
    }

    void Rigidbody::SetType(RigidbodyType type)
    {
        m_type = type;

        if (m_type == RigidbodyType::Static)
        {
            m_velocity = {};
            m_accumulatedForce = {};
        }
    }

    RigidbodyType Rigidbody::GetType() const
    {
        return m_type;
    }

    void Rigidbody::SetMass(float mass)
    {
        m_mass = std::isfinite(mass) ? std::max(mass, 0.0f) : 1.0f;
    }

    float Rigidbody::GetMass() const
    {
        return m_mass;

    }

    float Rigidbody::GetInverseMass() const
    {
        if (m_type != RigidbodyType::Dynamic || m_mass <= 0.0f)
            return 0.0f;

        return 1.0f / m_mass;
    }

    void Rigidbody::SetGravityScale(float scale) noexcept
    {
        m_gravityScale = std::isfinite(scale) ? scale : 1.0f;
    }

    float Rigidbody::GetGravityScale() const noexcept
    {
        return m_gravityScale;
    }

    void Rigidbody::SetLinearDamping(float damping) noexcept
    {
        m_linearDamping = std::isfinite(damping)
            ? std::max(damping, 0.0f)
            : 0.0f;
    }

    float Rigidbody::GetLinearDamping() const noexcept
    {
        return m_linearDamping;
    }

    void Rigidbody::SetPosition(const Vector3& position)
    {
        m_position = position;
    }

    const Vector3& Rigidbody::GetPosition() const
    {
        return m_position;

    }

    void Rigidbody::SetVelocity(const Vector3& velocity)
    {
        m_velocity = velocity;
    }

    const Vector3& Rigidbody::GetVelocity() const
    {
        return m_velocity;
    }

    void Rigidbody::ApplyForce(const Vector3& force)
    {
        if (m_type == RigidbodyType::Dynamic)
            m_accumulatedForce += force;
    }

    void Rigidbody::ApplyImpulse(const Vector3& impulse)
    {
        if (m_type == RigidbodyType::Dynamic)
            m_velocity += impulse * GetInverseMass();
    }

    void Rigidbody::ClearForces()
    {
        m_accumulatedForce = {};
    }
}
