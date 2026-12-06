#include "EditorLayer.h"

#include "EditorContext.h"
#include "../UI/EditorUI.h"
#include "../Debug/EditorDebugOverlay.h"
#include "../Project/ProjectManager.h"

namespace SSB::Editor

{
    EditorLayer::EditorLayer(EditorContext& context)
        : m_Context(context)
    {
    }

    void EditorLayer::OnAttach()
    {
        if (m_Attached)
            return;

        m_Context.AddLog(
            EditorLogLevel::Info,
            "Editor layer attached."
        );

        m_Context.GetNotificationService().Push(
            "SSB Editor initialized.",
            NotificationType::Success

        );

        m_Context.SetStatusMessage("SSB Editor is ready.");

        m_Attached = true;
    }

    void EditorLayer::OnDetach()
    {
        if (!m_Attached)
            return;

        m_Context.AddLog(
            EditorLogLevel::Info,
            "Editor layer detached."
        );

        m_Attached = false;
    }

    void EditorLayer::OnUpdate(float deltaTime)
    {
        if (!m_Attached)
            return;

        m_Context.GetDebugStats().Update(deltaTime);
        m_Context.GetNotificationService().Update(deltaTime);

        m_Context.TickRuntime(deltaTime);
    }


    void EditorLayer::OnUIRender(SSB::UI::Context& ui)
    {
        if (!m_Attached)

            return;

        // Interface principale.
        EditorUI::Render(m_Context,ui);

        // Overlay de débogage.
        if (m_Context.GetProjectManager().HasActiveProject() &&
            m_Context.GetDebugSettings().ShowDebugOverlay)
        {
            EditorDebugOverlay debugOverlay;
                debugOverlay.Render(
                m_Context.GetDebugSettings(),
                m_Context.GetDebugStats()
            );
        }
    }
}

