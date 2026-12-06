#pragma once

#include "../Scene/EditorScene.h"

namespace SSB::Editor
{
    enum class GizmoOperation
    {
        Translate,
        Rotate,
        Scale
    };

    class EditorGizmo
    {
    public:
        virtual ~EditorGizmo() = default;

        virtual GizmoOperation GetOperation() const noexcept = 0;

        virtual bool Apply(EditorEntity& entity,const float values[3]) = 0;

        void SetEnabled(bool enabled) noexcept;
        bool IsEnabled() const noexcept;

    protected:
        bool m_Enabled = true;
    };
}
