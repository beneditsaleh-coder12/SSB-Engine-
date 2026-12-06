#pragma once

namespace SSB::UI { class Context; }

namespace SSB::Editor
{
    class EditorContext;

    class EditorLayer
    {
    public:

        explicit EditorLayer(EditorContext& context);
        ~EditorLayer() = default;

        EditorLayer(const EditorLayer&) = delete;
        EditorLayer& operator=(const EditorLayer&) = delete;

        void OnAttach();
        void OnDetach();

        void OnUpdate(float deltaTime);
        void OnUIRender(SSB::UI::Context& ui);

    private:
        EditorContext& m_Context;
        bool m_Attached = false;
    };
}
