#include <SSB/Input/TouchSystem.h>
#include <SDL3/SDL.h>
#include <cmath>

namespace SSB::Input {
void TouchSystem::BeginFrame() noexcept {
    m_gesture = {};
    for (auto& [id, finger] : m_fingers) { (void)id; finger.Point.DeltaX=0; finger.Point.DeltaY=0; }
}
void TouchSystem::ProcessEvent(const SDL_Event& event) {
    const auto& e=event.tfinger;
    if(event.type==SDL_EVENT_FINGER_DOWN) {
        Finger f{}; f.Point={e.fingerID,e.x,e.y,0,0,e.pressure}; f.StartX=e.x; f.StartY=e.y; m_fingers[e.fingerID]=f;
    } else if(event.type==SDL_EVENT_FINGER_MOTION) {
        auto it=m_fingers.find(e.fingerID); if(it!=m_fingers.end()) {
            it->second.Point.X=e.x; it->second.Point.Y=e.y; it->second.Point.DeltaX+=e.dx; it->second.Point.DeltaY+=e.dy; it->second.Point.Pressure=e.pressure;
            m_gesture.PanX+=e.dx; m_gesture.PanY+=e.dy;
        }
    } else if(event.type==SDL_EVENT_FINGER_UP) {
        auto it=m_fingers.find(e.fingerID); if(it!=m_fingers.end()) {
            const float dx=e.x-it->second.StartX,dy=e.y-it->second.StartY;
            if(dx*dx+dy*dy<0.0004f) { const auto now=SDL_GetTicks(); m_gesture.Tap=true; m_gesture.DoubleTap=(now-m_lastTapTick)<350; m_lastTapTick=now; }
            m_fingers.erase(it);
        }
    }
    m_points.clear(); m_points.reserve(m_fingers.size());
    for(const auto& [id,f]:m_fingers){(void)id;m_points.push_back(f.Point);}
    if(m_points.size()>=2) {const float dx=m_points[0].X-m_points[1].X,dy=m_points[0].Y-m_points[1].Y;const float d=std::sqrt(dx*dx+dy*dy);if(m_previousPinchDistance>0)m_gesture.PinchDelta=d-m_previousPinchDistance;m_previousPinchDistance=d;} else m_previousPinchDistance=0;
}
void TouchSystem::Reset() noexcept {m_fingers.clear();m_points.clear();m_gesture={};m_previousPinchDistance=0;m_lastTapTick=0;}
}
