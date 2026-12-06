#include <SSB/Events/EventBus.h>
#include <algorithm>
namespace SSB::Events {
EventBus::Token EventBus::Subscribe(Uint32 type,Handler h){if(!h)return 0;const Token id=m_next++;m_handlers.push_back({id,type,std::move(h)});return id;}
bool EventBus::Unsubscribe(Token id)noexcept{const auto n=m_handlers.size();std::erase_if(m_handlers,[id](const Slot& s){return s.ID==id;});return n!=m_handlers.size();}
void EventBus::Publish(EventView& e){const auto snapshot=m_handlers;for(const auto& s:snapshot)if((s.Type==0||s.Type==e.Type)&&s.Callback){s.Callback(e);if(e.Handled)break;}}
void EventBus::Clear()noexcept{m_handlers.clear();}
}
