#pragma once

#include "EditorScene.h"

#include <vector>

namespace SSB::Editor
{
    class SceneHierarchy
    {
    public:
        explicit SceneHierarchy(EditorScene& scene);

        // Relations parent-enfant
        bool SetParent(EntityID childID, EntityID parentID);
        bool RemoveParent(EntityID childID);

        // Consultation de la hiérarchie
        EntityID GetParent(EntityID entityID) const noexcept;

        const std::vector<EntityID>* GetChildren(
            EntityID entityID
        ) const noexcept;

        std::vector<EntityID> GetRootEntities() const;

        bool IsDescendant(
            EntityID entityID,
            EntityID potentialAncestorID
        ) const noexcept;

        void Clear();

    private:
        EditorScene& m_Scene;

    };
}
