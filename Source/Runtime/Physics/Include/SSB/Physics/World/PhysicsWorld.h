#pragma once

#include "../PhysicsAPI.h"
#include "../Bodies/Rigidbody.h"

#include <vector>

namespace SSB::Physics
{
    class SSB_PHYSICS_API PhysicsWorld
    {
    public:
        PhysicsWorld() = default;
        ~PhysicsWorld() = default;

        PhysicsWorld(const PhysicsWorld&) = delete;
        PhysicsWorld& operator=(const PhysicsWorld&) = delete;


        void AddBody(Rigidbody& body);
        void RemoveBody(Rigidbody& body);
        void Clear();

        void SetGravity(const Vector3& gravity) noexcept;
        [[nodiscard]] const Vector3& GetGravity() const noexcept;

        void SetFixedTimeStep(float timeStep) noexcept;
        [[nodiscard]] float GetFixedTimeStep() const noexcept;

        void SetMaxSubSteps(unsigned int maxSubSteps) noexcept;

        void Step(float frameDeltaTime);

        [[nodiscard]] std::size_t

            GetBodyCount() const noexcept;

    private:
        void SimulateStep(float deltaTime);

    private:
        std::vector<Rigidbody*> m_bodies{};

        Vector3 m_gravity{ 0.0f, -9.81f, 0.0f };

        float m_fixedTimeStep{ 1.0f / 60.0f };
        float m_accumulator{ 0.0f };

        unsigned int m_maxSubSteps{ 8 };
    };
}
