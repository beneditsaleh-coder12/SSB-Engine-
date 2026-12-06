#pragma once
#include "AIAPI.h"
#include "../../../../Scene/Include/SSB/Scene/Scene.h"
namespace SSB::AI {
class SSB_AI_API PerceptionSystem {
public:
    [[nodiscard]] static bool CanSense(const SSB::SceneEntity& observer,const SSB::SceneEntity& target,float radius) noexcept;
    [[nodiscard]] static float Distance(const SSB::SceneEntity& a,const SSB::SceneEntity& b) noexcept;
};
}
