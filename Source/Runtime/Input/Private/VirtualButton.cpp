#include <SSB/Input/VirtualButton.h>
namespace SSB::Input {
VirtualButton::VirtualButton(NormalizedRect area):m_area(area){}
void VirtualButton::Update(const TouchSystem& touch)noexcept{m_previous=m_held;m_held=false;for(const auto& p:touch.GetTouches())if(p.X>=m_area.X&&p.X<=m_area.X+m_area.Width&&p.Y>=m_area.Y&&p.Y<=m_area.Y+m_area.Height){m_held=true;break;}}
}
