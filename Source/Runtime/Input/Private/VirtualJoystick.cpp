#include <SSB/Input/VirtualJoystick.h>
#include <algorithm>
#include <cmath>
namespace SSB::Input {
void VirtualJoystick::SetDeadZone(float zone) noexcept { m_deadZone=std::clamp(std::isfinite(zone)?zone:0.12f,0.0f,0.95f); }
void VirtualJoystick::Update(const TouchSystem& touch) noexcept {
    m_axis={}; m_active=false; const float cx=m_area.X+m_area.Width*0.5f,cy=m_area.Y+m_area.Height*0.5f;
    const float radius=std::max(0.001f,std::min(m_area.Width,m_area.Height)*0.5f);
    for(const TouchPoint& p:touch.GetTouches()) if(p.X>=m_area.X&&p.X<=m_area.X+m_area.Width&&p.Y>=m_area.Y&&p.Y<=m_area.Y+m_area.Height){
        float x=(p.X-cx)/radius,y=(cy-p.Y)/radius; const float len=std::sqrt(x*x+y*y); if(len>1){x/=len;y/=len;}
        const float magnitude=std::sqrt(x*x+y*y); if(magnitude<m_deadZone)return;
        const float scaled=std::clamp((magnitude-m_deadZone)/(1-m_deadZone),0.0f,1.0f)/std::max(magnitude,0.0001f);
        m_axis={x*scaled,y*scaled};m_active=true;return;
    }
}
}
