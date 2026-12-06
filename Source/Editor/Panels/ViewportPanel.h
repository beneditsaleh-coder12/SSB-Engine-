#pragma once

#include "EditorPanel.h"
#include "ViewportInput.h"
#include "../Renderer/EditorFramebuffer.h"
#include "../Renderer/EditorCamera.h"
#include "../Renderer/ViewportRenderer.h"
#include "../Gizmos/EditorGizmo.h"

#include <SSB/UI/Immediate.h>

#include <array>

namespace SSB::Editor
{
    class ViewportPanel final : public EditorPanel
    {
    public:
        ViewportPanel() = default;

        ~ViewportPanel();

        ViewportPanel(const ViewportPanel&) = delete;
        ViewportPanel& operator=(const ViewportPanel&) = delete;

        void OnSSBUIRender(EditorContext& context) override;

        [[nodiscard]]
        std::string_view GetName() const noexcept override
        {
            return "Viewport";
        }

        [[nodiscard]] float GetWidth() const noexcept;
        [[nodiscard]] float GetHeight() const noexcept;

        [[nodiscard]] bool IsFocused() const noexcept;
        [[nodiscard]] bool IsHovered() const noexcept;

    private:
        void DrawGizmo(
            EditorEntity& entity,
            const Mat4& viewProjection,
            const SSB::UI::Immediate::Float2& imagePosition,
            const SSB::UI::Immediate::Float2& imageSize
        );

    private:
        EditorFramebuffer m_Framebuffer;
        EditorCamera m_Camera;
        ViewportRenderer m_Renderer;
        ViewportInput m_Input;

        GizmoOperation m_GizmoOperation = GizmoOperation::Translate;


        bool m_GizmoVisible = false;
        bool m_GizmoDragging = false;

        int m_ActiveGizmoAxis = -1;

        SSB::UI::Immediate::Float2 m_DragStartMouse{};

        std::array<float, 3> m_InitialTransform{};

        float m_InitialRotationAngle = 0.0f;

        float m_Width = 0.0f;
        float m_Height = 0.0f;

        bool m_Focused = false;
        bool m_Hovered = false;
    };
}

