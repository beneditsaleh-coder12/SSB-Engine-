#pragma once

#include "AIAPI.h"
#include "Blackboard.h"
#include "NavigationSystem.h"
#include "../../../../Physics/Include/SSB/Physics/Bodies/Rigidbody.h"
#include "../../../../Scene/Include/SSB/Scene/Scene.h"

#include <cstddef>
#include <functional>
#include <unordered_map>

namespace SSB::AI
{
    enum class Behavior : unsigned char
    {
        Idle,
        Patrol,
        SeekTarget,
        FleeTarget,
        Wander,
        Guard,
        NavigateToTarget
    };

    struct AgentConfig
    {
        SSB::EntityID Entity{};
        SSB::EntityID Target{};
        Behavior Mode{ Behavior::Idle };
        float MoveSpeed{ 2.5f };
        float PatrolRadius{ 4.0f };
        float StopDistance{ 1.0f };
        float SightRadius{ 30.0f };
        float Acceleration{ 12.0f };
        float WanderRadius{ 2.0f };
    };

    class SSB_AI_API AISystem
    {
    public:
        bool Configure(const AgentConfig& config,
            const SSB::Physics::Vector3& spawnPosition);
        bool RemoveAgent(SSB::EntityID entityID);
        void Clear() noexcept;
        void Update(float deltaTime, const SSB::Scene& scene,
            const std::function<SSB::Physics::Rigidbody*(SSB::EntityID)>& bodyLookup);
        [[nodiscard]] std::size_t GetAgentCount() const noexcept;
        [[nodiscard]] bool HasAgent(SSB::EntityID entityID) const noexcept;
        [[nodiscard]] Blackboard* GetBlackboard(SSB::EntityID entityID) noexcept;
        [[nodiscard]] NavigationSystem& GetNavigationSystem() noexcept { return m_navigation; }

    private:
        struct Agent
        {
            AgentConfig Config{};
            SSB::Physics::Vector3 Origin{};
            bool PatrolForward{ true };
            float WanderPhase{};
            SSB::Physics::Vector3 LastKnownTarget{};
            bool HasLastKnownTarget{};
            std::vector<SSB::Physics::Vector3> Path{};
            std::size_t PathIndex{};
            float PathRefresh{};
        };

        std::unordered_map<SSB::EntityID, Agent> m_agents{};
        std::unordered_map<SSB::EntityID, Blackboard> m_blackboards{};
        NavigationSystem m_navigation{};
    };
}
