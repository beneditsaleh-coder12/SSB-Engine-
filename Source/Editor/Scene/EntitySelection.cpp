#include "../Scene/EnttitySelection.h"

namespace SSB::Editor
{
    bool EntitySelection::Select(
        EditorScene& scene,
        EntityID entityID
    )
    {
        if (!scene.HasEntity(entityID))
        {
            return false;
        }

        m_SelectedEntityID = entityID;

        return true;
    }

    void EntitySelection::Clear() noexcept
    {
        m_SelectedEntityID = 0;
    }


    bool EntitySelection::HasSelection() const noexcept
    {
        return m_SelectedEntityID != 0;
    }

    EntityID EntitySelection::GetSelectedEntity() const noexcept
    {
        return m_SelectedEntityID;
    }

    bool EntitySelection::IsSelected(
        EntityID entityID
    ) const noexcept
    {
        return m_SelectedEntityID == entityID
            && m_SelectedEntityID != 0;
    }


    void EntitySelection::Validate(
        const EditorScene& scene
    ) noexcept
    {
        if (m_SelectedEntityID != 0
            && !scene.HasEntity(m_SelectedEntityID))
        {
            Clear();
        }
    }
}
