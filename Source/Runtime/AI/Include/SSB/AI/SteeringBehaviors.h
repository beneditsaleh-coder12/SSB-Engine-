#pragma once
#include "AIAPI.h"
#include "../../../../Physics/Include/SSB/Physics/Bodies/Rigidbody.h"
namespace SSB::AI::Steering {
SSB_AI_API SSB::Physics::Vector3 Seek(const SSB::Physics::Vector3& from,const SSB::Physics::Vector3& target,float speed,float stopDistance=0.0f) noexcept;
SSB_AI_API SSB::Physics::Vector3 Flee(const SSB::Physics::Vector3& from,const SSB::Physics::Vector3& target,float speed,float panicRadius) noexcept;
SSB_AI_API SSB::Physics::Vector3 Arrive(const SSB::Physics::Vector3& from,const SSB::Physics::Vector3& target,float speed,float slowRadius) noexcept;
SSB_AI_API SSB::Physics::Vector3 Accelerate(const SSB::Physics::Vector3& current,const SSB::Physics::Vector3& desired,float maxAcceleration,float deltaTime) noexcept;
}
