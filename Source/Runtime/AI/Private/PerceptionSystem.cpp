#include <SSB/AI/PerceptionSystem.h>
#include <cmath>
namespace SSB::AI {
float PerceptionSystem::Distance(const SSB::SceneEntity& a,const SSB::SceneEntity& b) noexcept {const auto& x=a.TransformData.Position;const auto& y=b.TransformData.Position;const float dx=x.X-y.X,dy=x.Y-y.Y,dz=x.Z-y.Z;return std::sqrt(dx*dx+dy*dy+dz*dz);}
bool PerceptionSystem::CanSense(const SSB::SceneEntity& a,const SSB::SceneEntity& b,float r) noexcept {return a.Active&&b.Active&&std::isfinite(r)&&r>=0&&Distance(a,b)<=r;}
}
