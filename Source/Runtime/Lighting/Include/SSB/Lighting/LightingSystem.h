#pragma once
#include "LightingAPI.h"
#include <SSB/Scene/Scene.h>
#include <SSB/Math/Vector3.h>
#include <vector>
namespace SSB::Lighting {
struct LightData {
    SSB::SceneLightType Type{ SSB::SceneLightType::Point };
    SSB::Vector3 Position{}, Direction{0.0f,0.0f,-1.0f}, Color{1.0f};
    float Intensity{1.0f}, Range{10.0f}, InnerConeDegrees{20.0f}, OuterConeDegrees{30.0f};
    bool CastShadows{};
    SSB::EntityID Entity{};
};
class SSB_LIGHTING_API LightingSystem final {
public:
    void Update(const SSB::Scene& scene);
    void Clear() noexcept;
    void SetShadowsEnabled(bool enabled) noexcept { m_ShadowsEnabled = enabled; }
    [[nodiscard]] bool AreShadowsEnabled() const noexcept { return m_ShadowsEnabled; }
    [[nodiscard]] const std::vector<LightData>& GetLights() const noexcept { return m_Lights; }
private:
    std::vector<LightData> m_Lights;
    bool m_ShadowsEnabled{ true };
};
}
