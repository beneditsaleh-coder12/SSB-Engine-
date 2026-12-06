#pragma once

#include <memory>
#include <vector>

namespace SSB::UI { class Context; }

namespace SSB::Editor
{
    class EditorContext;
    class EditorPanel;

    class EditorUI
    {
    public:

        static void Initialize();
        static void Shutdown();

        static void Render(EditorContext& context, SSB::UI::Context& ui);
        [[nodiscard]] static bool SaveLayout();
        [[nodiscard]] static bool LoadLayout();

    private:
        static bool s_Initialized;

        static std::vector<std::unique_ptr<EditorPanel>> s_Panels;
    };
}

