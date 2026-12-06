#pragma once

#include <SSB/Physics/PhysicsAPI.h>
#include <SSB/Physics/Bodies/Rigidbody.h>

namespace SSB::Physics
{
    class SSB_PHYSICS_API CharacterController
    {
    public:
        explicit CharacterController(Rigidbody& body);

        void SetMoveSpeed(float speed) noexcept;
        void SetGravity(float gravity) noexcept;


        void Move(const Vector3& direction, float deltaTime);
        void Jump(float force);

        [[nodiscard]] bool IsGrounded() const noexcept;
        void SetGrounded(bool grounded) noexcept;

    private:
        Rigidbody* m_body{};
        float m_moveSpeed{ 5.0f };
        float m_gravity{ -9.81f };
        bool m_grounded{ false };
    };
}
