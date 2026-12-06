#include "ScaleGizmo.h"

namespace SSB::Editor
{
    GizmoOperation ScaleGizmo::GetOperation() const noexcept
    {
        return GizmoOperation::Scale;
    }

    bool ScaleGizmo::Apply(
        EditorEntity& entity,
        const float values[3])
    {
        if (!m_Enabled || !values)
            return false;

        for (int i = 0; i < 3; ++i)

            entity.Transform.Scale[i] = values[i];

        return true;
    }
}
