#include <SSB/Physics/World/PhysicsWorld.h>

#include <algorithm>
#include <cmath>

namespace SSB::Physics
{
    void PhysicsWorld::AddBody(Rigidbody& body)
    {
        const auto iterator = std::find(

            m_bodies.begin(),
            m_bodies.end(),
            &body
        );

        if (iterator == m_bodies.end())
        {
            m_bodies.push_back(&body);
        }
    }

    void PhysicsWorld::RemoveBody(Rigidbody& body)
    {
        std::erase(m_bodies, &body);
    }

    void PhysicsWorld::Clear()
    {
        m_bodies.clear();

        m_accumulator = 0.0f;
    }

    void PhysicsWorld::SetGravity(const Vector3& gravity) noexcept
    {
        m_gravity = {
            std::isfinite(gravity.x) ? gravity.x : 0.0f,
            std::isfinite(gravity.y) ? gravity.y : -9.81f,
            std::isfinite(gravity.z) ? gravity.z : 0.0f
        };
    }

    const Vector3& PhysicsWorld::GetGravity() const noexcept
    {
        return m_gravity;
    }

    void PhysicsWorld::SetFixedTimeStep(float timeStep) noexcept
    {
        if (std::isfinite(timeStep) && timeStep > 0.0f)
        {

            m_fixedTimeStep = std::clamp(timeStep, 0.0001f, 0.25f);
        }
    }

    float PhysicsWorld::GetFixedTimeStep() const noexcept
    {
        return m_fixedTimeStep;
    }

    void PhysicsWorld::SetMaxSubSteps(unsigned int maxSubSteps) noexcept
    {
        m_maxSubSteps = std::clamp(maxSubSteps, 1u, 64u);
    }

    std::size_t PhysicsWorld::GetBodyCount() const noexcept

    {
        return m_bodies.size();
    }

    void PhysicsWorld::Step(float frameDeltaTime)
    {
        if (!std::isfinite(frameDeltaTime) || frameDeltaTime <= 0.0f)
        {
            return;
        }

        // Bound catch-up work after a hitch so a debugger pause cannot trigger
        // an unbounded backlog or a physics spiral of death.
        const float maxFrameDelta = m_fixedTimeStep * static_cast<float>(m_maxSubSteps);
        m_accumulator = std::min(m_accumulator + std::min(frameDeltaTime, maxFrameDelta), maxFrameDelta);

        unsigned int subSteps{ 0 };

        while (m_accumulator >= m_fixedTimeStep &&
            subSteps < m_maxSubSteps)
        {

            SimulateStep(m_fixedTimeStep);

            m_accumulator -= m_fixedTimeStep;
            ++subSteps;
        }

        if (subSteps > 0)
        {
            for (Rigidbody* body : m_bodies)
            {
                if (body != nullptr)
                {
                    body->ClearForces();
                }
            }
        }

        if (subSteps == m_maxSubSteps &&
            m_accumulator >= m_fixedTimeStep)
        {

            m_accumulator = std::fmod(
                m_accumulator,
                m_fixedTimeStep
            );
        }
    }

    void PhysicsWorld::SimulateStep(float deltaTime)
    {
        for (Rigidbody* body : m_bodies)
        {
            if (body == nullptr)
            {
                continue;
            }

            if (body->m_type == RigidbodyType::Static)
            {
                continue;

            }

            if (body->m_type == RigidbodyType::Kinematic)
            {
                body->m_position += body->m_velocity * deltaTime;
                continue;
            }

            const Vector3 acceleration =
                m_gravity * body->m_gravityScale +
                body->m_accumulatedForce * body->GetInverseMass();

            body->m_velocity += acceleration * deltaTime;
            body->m_velocity = body->m_velocity * std::exp(
                -body->m_linearDamping * deltaTime);
            body->m_position += body->m_velocity * deltaTime;
        }
    }

}
