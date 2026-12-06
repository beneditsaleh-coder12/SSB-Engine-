#pragma once
#include "Types.h"
namespace SSB::UI {
enum class EventType : std::uint8_t { PointerMove, PointerDown, PointerUp, TextInput, Backspace, Enter };
struct Event { EventType Type{}; Vec2 Pointer{}; std::string Text{}; };
}
