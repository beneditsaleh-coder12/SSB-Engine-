#include "TranslateGizmo.h"

namespace SSB::Editor
{
    GizmoOperation

        TranslateGizmo::GetOperation() const noexcept
    {
        return GizmoOperation::Translate;
    }

    bool TranslateGizmo::Apply(
        EditorEntity& entity,
        const float values[3])
    {
        if (!m_Enabled || !values)
            return false;

        for (int i = 0; i < 3; ++i)
            entity.Transform.Position[i] = values[i];

        return true;
    }
}
