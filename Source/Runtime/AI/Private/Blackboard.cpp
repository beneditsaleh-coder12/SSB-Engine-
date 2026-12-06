#include <SSB/AI/Blackboard.h>
namespace SSB::AI {
void Blackboard::Set(std::string key,BlackboardValue value){m_values.insert_or_assign(std::move(key),std::move(value));}
bool Blackboard::Erase(const std::string& key)noexcept{return m_values.erase(key)!=0;}
void Blackboard::Clear()noexcept{m_values.clear();}
const BlackboardValue* Blackboard::Find(const std::string& key)const noexcept{auto it=m_values.find(key);return it==m_values.end()?nullptr:&it->second;}
}
