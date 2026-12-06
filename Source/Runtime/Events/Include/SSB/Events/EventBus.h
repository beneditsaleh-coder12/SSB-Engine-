#pragma once
#include "EventsAPI.h"
#include <SDL3/SDL_events.h>
#include <cstdint>
#include <functional>
#include <unordered_map>
#include <vector>
namespace SSB::Events {
struct EventView { Uint32 Type{}; const SDL_Event* Native{}; bool Handled{}; };
class SSB_EVENTS_API EventBus {
public:
    using Token=std::uint64_t; using Handler=std::function<void(EventView&)>;
    Token Subscribe(Uint32 type,Handler handler);
    bool Unsubscribe(Token token) noexcept;
    void Publish(EventView& event);
    void Clear() noexcept;
    [[nodiscard]] std::size_t GetSubscriberCount() const noexcept { return m_handlers.size(); }
private:
    struct Slot { Token ID{}; Uint32 Type{}; Handler Callback{}; };
    Token m_next{1}; std::vector<Slot> m_handlers{};
};
}
