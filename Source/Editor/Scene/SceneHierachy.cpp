#include "../Scene/SceneHierachy.h"

namespace SSB::Editor
{


    SceneHierarchy::SceneHierarchy(EditorScene& scene)
        : m_Scene(scene)
    {
    }

    bool SceneHierarchy::SetParent(
        EntityID childID,
        EntityID parentID
    )
    {
        if (childID == parentID)
        {
            return false;
        }

        EditorEntity* child = m_Scene.GetEntity(childID);
        EditorEntity* parent = m_Scene.GetEntity(parentID);

        if (!child || !parent)
        {
            return false;
        }

        // Empêcher les cycles dans la hiérarchie.
        if (IsDescendant(parentID, childID))
        {
            return false;
        }

        // Si l'entité possède déjà un parent, la détacher.
        if (child->ParentID != 0)
        {
            if (EditorEntity* oldParent =
                m_Scene.GetEntity(child->ParentID))
            {
                auto& oldChildren = oldParent -> Children;

for (auto iterator = oldChildren.begin();
    iterator != oldChildren.end();
    ++iterator)
{
    if (*iterator == childID)
    {
        oldChildren.erase(iterator);
        break;
    }
}
            }
        }

        child->ParentID = parentID;

        // Éviter les doublons dans la liste des enfants.
        for (EntityID existingChild : parent -> Children)
        {
            if (existingChild == childID)
            {
                return true;
            }
        }

        parent->Children.push_back(childID);

        return true;
    }

    bool SceneHierarchy::RemoveParent(EntityID childID)
    {
        EditorEntity* child = m_Scene.GetEntity(childID);

        if (!child || child->ParentID == 0)

        {
            return false;
        }

        EditorEntity* parent =
            m_Scene.GetEntity(child->ParentID);

        if (parent)
        {
            auto& children = parent->Children;

            for (auto iterator = children.begin();
                iterator != children.end();
                ++iterator)
            {
                if (*iterator == childID)
                {
                    children.erase(iterator);
                    break;
                }
            }

        }

        child->ParentID = 0;

        return true;
    }

    EntityID SceneHierarchy::GetParent(
        EntityID entityID
    ) const noexcept
    {
        const EditorEntity* entity =
            m_Scene.GetEntity(entityID);

        return entity ? entity->ParentID : 0;
    }

    const std::vector<EntityID>*
        SceneHierarchy::GetChildren(EntityID entityID) const noexcept
    {

        const EditorEntity* entity =
            m_Scene.GetEntity(entityID);

        return entity ? &entity->Children : nullptr;
    }

    std::vector<EntityID> SceneHierarchy::GetRootEntities() const
    {
        std::vector<EntityID> roots;

        for (EntityID entityID : m_Scene.GetEntityOrder())
        {
            const EditorEntity* entity =
                m_Scene.GetEntity(entityID);

            if (entity && entity->ParentID == 0)
            {
                roots.push_back(entityID);

            }
        }

        return roots;
    }

    bool SceneHierarchy::IsDescendant(
        EntityID entityID,
        EntityID potentialAncestorID
    ) const noexcept
    {
        const EditorEntity* entity =
            m_Scene.GetEntity(entityID);

        while (entity && entity->ParentID != 0)
        {
            if (entity->ParentID == potentialAncestorID)
            {
                return true;
            }


            entity = m_Scene.GetEntity(entity->ParentID);
        }

        return false;
    }

    void SceneHierarchy::Clear()
    {
        for (EntityID entityID : m_Scene.GetEntityOrder())
        {
            EditorEntity* entity =
                m_Scene.GetEntity(entityID);

            if (entity)
            {
                entity->ParentID = 0;
                entity->Children.clear();
            }

        }
    }
}




