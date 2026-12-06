#include <SSB/AI/AISystem.h>
#include <SSB/AI/SteeringBehaviors.h>
#include <SSB/AI/PerceptionSystem.h>

#include <algorithm>
#include <cmath>

namespace SSB::AI
{
    bool AISystem::Configure(
        const AgentConfig& config,
        const SSB::Physics::Vector3& spawnPosition)
    {
        if (config.Entity == 0)
            return false;

        auto [it, inserted] = m_agents.try_emplace(config.Entity);
        Agent& agent = it->second;
        if (inserted)
            agent.Origin = spawnPosition;

        agent.Config = config;
        agent.Config.MoveSpeed = std::isfinite(config.MoveSpeed)
            ? std::max(config.MoveSpeed, 0.0f) : 2.5f;
        agent.Config.PatrolRadius = std::isfinite(config.PatrolRadius)
            ? std::max(config.PatrolRadius, 0.0f) : 4.0f;
        agent.Config.StopDistance = std::isfinite(config.StopDistance)
            ? std::max(config.StopDistance, 0.0f) : 1.0f;
        agent.Config.SightRadius = std::isfinite(config.SightRadius)
            ? std::max(config.SightRadius, 0.0f) : 30.0f;
        agent.Config.Acceleration = std::isfinite(config.Acceleration)
            ? std::max(config.Acceleration, 0.0f) : 12.0f;
        agent.Config.WanderRadius = std::isfinite(config.WanderRadius)
            ? std::max(config.WanderRadius, 0.0f) : 2.0f;
        return true;
    }

    bool AISystem::RemoveAgent(SSB::EntityID entityID)
    {
        m_blackboards.erase(entityID);
        return m_agents.erase(entityID) != 0;
    }

    void AISystem::Clear() noexcept
    {
        m_agents.clear();
        m_blackboards.clear();
        m_navigation.Clear();
    }

    void AISystem::Update(
        float deltaTime,
        const SSB::Scene& scene,
        const std::function<SSB::Physics::Rigidbody*(SSB::EntityID)>& bodyLookup)
    {
        if (!std::isfinite(deltaTime) || deltaTime <= 0.0f)
            return;

        for (auto& [entityID, agent] : m_agents)
        {
            const SSB::SceneEntity* self = scene.GetEntity(entityID);
            SSB::Physics::Rigidbody* body = bodyLookup(entityID);
            if (!self || !self->Active || !body)
                continue;

            const auto position = body->GetPosition();
            SSB::Physics::Vector3 desired{};
            const AgentConfig& config = agent.Config;
            auto& blackboard=m_blackboards[entityID];
            blackboard.Set("Position",position);

            if (config.Mode == Behavior::Patrol && config.PatrolRadius > 0.0f)
            {
                const float endX = agent.Origin.x +
                    (agent.PatrolForward ? config.PatrolRadius : -config.PatrolRadius);
                    const float difference = endX - position.x;
                if (std::abs(difference) < 0.15f)
                {
                    agent.PatrolForward = !agent.PatrolForward;
                }
                else
                {
                        desired.x = difference > 0.0f ? config.MoveSpeed : -config.MoveSpeed;
                }
            }
            else if (config.Mode == Behavior::SeekTarget)
            {
                const SSB::SceneEntity* target = scene.GetEntity(config.Target);
                if (target && PerceptionSystem::CanSense(*self, *target, config.SightRadius))
                {
                    agent.LastKnownTarget = {target->TransformData.Position.X,target->TransformData.Position.Y,target->TransformData.Position.Z};
                    agent.HasLastKnownTarget = true;
                    blackboard.Set("TargetVisible",true);
                    blackboard.Set("LastKnownTarget",agent.LastKnownTarget);
                }
                else blackboard.Set("TargetVisible",false);
                if (agent.HasLastKnownTarget)
                    desired = Steering::Arrive(position, agent.LastKnownTarget, config.MoveSpeed, std::max(config.StopDistance,0.01f));
            }
            else if (config.Mode == Behavior::FleeTarget) {
                const SSB::SceneEntity* target=scene.GetEntity(config.Target);
                if(target&&PerceptionSystem::CanSense(*self,*target,config.SightRadius)) {
                    const SSB::Physics::Vector3 targetPosition{target->TransformData.Position.X,target->TransformData.Position.Y,target->TransformData.Position.Z};
                    desired=Steering::Flee(position,targetPosition,config.MoveSpeed,config.SightRadius);
                }
            }
            else if(config.Mode==Behavior::Wander) {
                agent.WanderPhase=std::fmod(agent.WanderPhase+deltaTime*(0.7f+static_cast<float>(entityID%11)*0.03f),6.2831853f);
                const float forwardX=std::cos(agent.WanderPhase),forwardZ=std::sin(agent.WanderPhase);
                const float targetX=agent.Origin.x+forwardX*config.WanderRadius;
                const float targetZ=agent.Origin.z+forwardZ*config.WanderRadius;
                desired=Steering::Seek(position,{targetX,position.y,targetZ},config.MoveSpeed);
            }
            else if(config.Mode==Behavior::Guard) {
                desired=Steering::Arrive(position,agent.Origin,config.MoveSpeed,std::max(config.StopDistance,0.1f));
            }
            else if(config.Mode==Behavior::NavigateToTarget) {
                const SSB::SceneEntity* target=scene.GetEntity(config.Target);
                if(target&&target->Active) {
                    const SSB::Physics::Vector3 destination{target->TransformData.Position.X,target->TransformData.Position.Y,target->TransformData.Position.Z};
                    agent.PathRefresh-=deltaTime;
                    if(agent.Path.empty()||agent.PathRefresh<=0.0f) {
                        if(m_navigation.FindPath(position,destination,agent.Path))agent.PathIndex=agent.Path.size()>1?1:0;
                        else {agent.Path.clear();agent.PathIndex=0;}
                        agent.PathRefresh=0.5f;
                    }
                    if(!agent.Path.empty()&&agent.PathIndex<agent.Path.size()) {
                        const auto waypoint=agent.Path[agent.PathIndex];
                        const float dx=waypoint.x-position.x,dz=waypoint.z-position.z;
                        if(dx*dx+dz*dz<0.16f&&agent.PathIndex+1<agent.Path.size())++agent.PathIndex;
                        const auto next=agent.Path[agent.PathIndex];
                        desired=Steering::Arrive(position,next,config.MoveSpeed,0.15f);
                    } else {
                        desired=Steering::Arrive(position,destination,config.MoveSpeed,std::max(config.StopDistance,0.1f));
                    }
                    blackboard.Set("NavigationPathLength",static_cast<std::int64_t>(agent.Path.size()));
                }
            }

            SSB::Physics::Vector3 velocity = body->GetVelocity();
            const SSB::Physics::Vector3 planar{velocity.x,0.0f,velocity.z};
            const SSB::Physics::Vector3 smoothed=Steering::Accelerate(planar,{desired.x,0.0f,desired.z},config.Acceleration,deltaTime);
            velocity.x=smoothed.x; velocity.z=smoothed.z;
            body->SetVelocity(velocity);
        }
    }

    std::size_t AISystem::GetAgentCount() const noexcept
    {
        return m_agents.size();
    }

    bool AISystem::HasAgent(SSB::EntityID entityID) const noexcept
    {
        return m_agents.contains(entityID);
    }

    Blackboard* AISystem::GetBlackboard(SSB::EntityID entityID) noexcept
    { auto it=m_blackboards.find(entityID);return it==m_blackboards.end()?nullptr:&it->second; }
}
