#pragma once

#include "EditorScene.h"

namespace SSB::Editor

{
    class EntitySelection
    {
    public:
        EntitySelection() = default;

        bool Select(EditorScene& scene, EntityID entityID);

        void Clear() noexcept;

        bool HasSelection() const noexcept;

        EntityID GetSelectedEntity() const noexcept;

        bool IsSelected(EntityID entityID) const noexcept;

        void Validate(const EditorScene& scene) noexcept;


    private:
        EntityID m_SelectedEntityID = 0;
    };
}





