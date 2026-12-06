#pragma once
#include <functional>
#include <string_view>

namespace SSB::Editor
{
    class EditorMenuBar
    {
    public:
        static void BeginFrame();
        static void Render(const std::function<void(std::string_view)>& openPanel,
            class EditorContext& context,
            const std::function<bool()>& saveLayout,
            const std::function<bool()>& loadLayout);
    };
}
