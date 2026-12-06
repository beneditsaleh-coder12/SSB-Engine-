#pragma once

#include "EditorGizmo.h"

namespace SSB::Editor
{
    class TranslateGizmo final : public EditorGizmo
    {
    public:
        GizmoOperation GetOperation() const

            noexcept override;

        bool Apply(
            EditorEntity& entity,
            const float values[3]) override;
    };
}



