#include <SSB/Input/InputActionMap.h>
#include <utility>
namespace SSB::Input {
void InputActionMap::BindKey(std::string a,Key k){m_bindings[std::move(a)].push_back({k,MouseButton::Count});}
void InputActionMap::BindMouse(std::string a,MouseButton b){m_bindings[std::move(a)].push_back({Key::Unknown,b});}
void InputActionMap::Clear(std::string_view a){m_bindings.erase(std::string(a));}
bool InputActionMap::IsPressed(std::string_view a,const ::Input& i)const{auto it=m_bindings.find(std::string(a));if(it==m_bindings.end())return false;for(auto b:it->second)if((b.Keyboard!=Key::Unknown&&i.IsKeyPressed(b.Keyboard))||(b.Mouse!=MouseButton::Count&&i.IsMouseButtonPressed(b.Mouse)))return true;return false;}
bool InputActionMap::IsHeld(std::string_view a,const ::Input& i)const{auto it=m_bindings.find(std::string(a));if(it==m_bindings.end())return false;for(auto b:it->second)if((b.Keyboard!=Key::Unknown&&i.IsKeyHeld(b.Keyboard))||(b.Mouse!=MouseButton::Count&&i.IsMouseButtonHeld(b.Mouse)))return true;return false;}
}
