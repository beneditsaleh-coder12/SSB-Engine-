#pragma once
#include "InputAPI.h"
#include "Input.h"
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
namespace SSB::Input {
struct ActionBinding { Key Keyboard{Key::Unknown}; MouseButton Mouse{MouseButton::Count}; };
class SSB_INPUT_API InputActionMap {
public:
    void BindKey(std::string action, Key key);
    void BindMouse(std::string action, MouseButton button);
    void Clear(std::string_view action);
    [[nodiscard]] bool IsPressed(std::string_view action,const ::Input& input) const;
    [[nodiscard]] bool IsHeld(std::string_view action,const ::Input& input) const;
private: std::unordered_map<std::string,std::vector<ActionBinding>> m_bindings{};
};
}
