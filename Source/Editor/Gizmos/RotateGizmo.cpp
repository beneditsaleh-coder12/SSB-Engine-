#include "RotateGizmo.h"

namespace SSB::Editor
{

    GizmoOperation RotateGizmo::GetOperation() const noexcept
    {
        return GizmoOperation::Rotate;
    }

    bool RotateGizmo::Apply(
        EditorEntity& entity,
        const float values[3])
    {
        if (!m_Enabled || !values)
            return false;

        for (int i = 0; i < 3; ++i)
            entity.Transform.Rotation[i] = values[i];

        return true;
    }
}


