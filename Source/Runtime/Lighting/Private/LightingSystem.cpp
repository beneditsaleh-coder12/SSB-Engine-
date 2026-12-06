#include <SSB/Lighting/LightingSystem.h>
#include <algorithm>
namespace SSB::Lighting {
void LightingSystem::Update(const SSB::Scene& scene) {
    m_Lights.clear();
    for (const auto& [id, ptr] : scene.GetEntities()) {
        if (!ptr || !ptr->Active || !ptr->Light.Enabled) continue;
        const auto& c = ptr->Light;
        LightData light{};
        light.Entity = id; light.Type = c.Type;
        light.Position = ptr->TransformData.Position;
        light.Direction = ptr->TransformData.Rotation.Rotate({0.0f,0.0f,-1.0f}).Normalized();
        light.Color = {std::max(c.Color[0],0.0f),std::max(c.Color[1],0.0f),std::max(c.Color[2],0.0f)};
        light.Intensity = std::clamp(c.Intensity,0.0f,100000.0f);
        light.Range = std::clamp(c.Range,0.01f,100000.0f);
        light.InnerConeDegrees = std::clamp(c.InnerConeDegrees,0.0f,89.0f);
        light.OuterConeDegrees = std::clamp(c.OuterConeDegrees,light.InnerConeDegrees,89.9f);
        light.CastShadows = c.CastShadows;
        m_Lights.push_back(light);
    }
    std::sort(m_Lights.begin(),m_Lights.end(),[](const auto& a,const auto& b){
        const bool aShadow=a.CastShadows&&a.Type==SSB::SceneLightType::Directional;
        const bool bShadow=b.CastShadows&&b.Type==SSB::SceneLightType::Directional;
        if(aShadow!=bShadow)return aShadow;
        return a.Entity<b.Entity;
    });
}
void LightingSystem::Clear() noexcept { m_Lights.clear(); }
}
