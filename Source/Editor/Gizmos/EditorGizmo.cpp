#include "EditorGizmo.h"

namespace SSB::Editor
{
    void EditorGizmo::SetEnabled(bool enabled) noexcept
    {
        m_Enabled = enabled;
    }

    bool EditorGizmo::IsEnabled() const noexcept
    {
        return m_Enabled;
    }
}
