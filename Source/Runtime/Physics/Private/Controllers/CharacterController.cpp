#include <SSB/Physics/Controllers/CharacterController.h>

namespace SSB::Physics
{
    CharacterController::CharacterController(Rigidbody& body)
        : m_body{ &body }
    {
    }

    void CharacterController::SetMoveSpeed(float speed) noexcept

    {
        m_moveSpeed = speed > 0.0f ? speed : 0.0f;
    }

    void CharacterController::SetGravity(float gravity) noexcept
    {
        m_gravity = gravity;
    }

    void CharacterController::Move(
        const Vector3& direction,
        float deltaTime)
    {
        if (!m_body || deltaTime <= 0.0f)
            return;

        Vector3 velocity = m_body->GetVelocity();


        velocity.x = direction.x * m_moveSpeed;
        velocity.z = direction.z * m_moveSpeed;

        if (!m_grounded)
            velocity.y += m_gravity * deltaTime;

        m_body->SetVelocity(velocity);
        m_body->SetPosition(
            m_body->GetPosition() + velocity * deltaTime
        );
    }

    void CharacterController::Jump(float force)
    {
        if (!m_body || !m_grounded || force <= 0.0f)

            return;

        Vector3 velocity = m_body->GetVelocity();
        velocity.y = force;

        m_body->SetVelocity(velocity);
        m_grounded = false;
    }

    bool CharacterController::IsGrounded() const noexcept
    {
        return m_grounded;
    }

    void CharacterController::SetGrounded(bool grounded) noexcept
    {
        m_grounded = grounded;

    }
}


