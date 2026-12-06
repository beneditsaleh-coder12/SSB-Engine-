#include "EditorID.h"

#include <atomic>

namespace SSB::Editor
{

    namespace
    {
        std::atomic<EditorID::Value> NextID{ 1 };
    }

    EditorID::Value EditorID::Generate() noexcept
    {
        return NextID.fetch_add(1, std::memory_order_relaxed);
    }
}
