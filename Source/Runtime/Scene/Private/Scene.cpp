#include "SSB/Scene/Scene.h"

namespace SSB
{
    SceneEntity* Scene::CreateEntity(const std::string& name)
    {
        const EntityID id = m_nextEntityID++;

        auto entity = std::make_unique<SceneEntity>(id, name);
        SceneEntity* result = entity.get();

        m_entities.emplace(id, std::move(entity));

        return result;
    }

    bool Scene::DestroyEntity(EntityID id)
    {

        auto it = m_entities.find(id);

        if (it == m_entities.end())
            return false;

        SceneEntity* entity = it->second.get();

        if (entity->ParentID != 0)
        {
            if (SceneEntity* parent = GetEntity(entity->ParentID))
            {
                auto& children = parent->Children;

                children.erase(
                    std::remove(children.begin(), children.end(), id),
                    children.end()
                );
            }
        }


        for (EntityID childID : entity->Children)
        {
            if (SceneEntity* child = GetEntity(childID))
                child->ParentID = 0;
        }

        m_entities.erase(it);
        return true;
    }

    SceneEntity* Scene::GetEntity(EntityID id) noexcept
    {
        auto it = m_entities.find(id);
        return it != m_entities.end() ? it->second.get() : nullptr;
    }

    const SceneEntity*

        Scene::GetEntity(EntityID id) const noexcept
    {
        auto it = m_entities.find(id);
        return it != m_entities.end() ? it->second.get() : nullptr;
    }

    bool Scene::SetParent(EntityID childID, EntityID parentID)
    {
        if (childID == parentID)
            return false;

        SceneEntity* child = GetEntity(childID);
        SceneEntity* parent = GetEntity(parentID);

        if (!child || !parent)
            return false;

        if (IsDescendant(parentID, childID))
            return false;

        if (child->ParentID == parentID)
            return true;

        RemoveParent(childID);

        child->ParentID = parentID;
        parent->Children.push_back(childID);

        return true;
    }

    bool Scene::RemoveParent(EntityID childID)
    {
        SceneEntity* child = GetEntity(childID);

        if (!child || child->ParentID == 0)
            return false;


        if (SceneEntity* parent = GetEntity(child->ParentID))
        {
            auto& children = parent->Children;

            children.erase(
                std::remove(children.begin(), children.end(), childID),
                children.end()
            );
        }

        child->ParentID = 0;
        return true;
    }

    void Scene::Clear() noexcept
    {
        m_entities.clear();
        m_nextEntityID = 1;

    }

    std::size_t Scene::GetEntityCount() const noexcept
    {
        return m_entities.size();
    }

    bool Scene::HasEntity(EntityID id) const noexcept
    {
        return m_entities.contains(id);
    }

    bool Scene::IsDescendant(EntityID entityID, EntityID possibleAncestorID) const noexcept
    {
        const SceneEntity* entity = GetEntity(entityID);

        while (entity && entity->ParentID != 0)
        {
            if (entity->ParentID == possibleAncestorID)
                return true;

            entity = GetEntity(entity->ParentID);
        }

        return false;
    }

    const std::unordered_map<EntityID, std::unique_ptr<SceneEntity>>& Scene::GetEntities() const noexcept
    {
        return m_entities;
    }
}
