#pragma once

#include "SceneAPI.h"
#include "SceneEntity.h"

#include <memory>
#include <string>
#include <unordered_map>

namespace SSB
{
    class SSB_SCENE_API Scene
    {
    public:
        Scene() = default;
        ~Scene() = default;

        Scene(const Scene&) = delete;
        Scene& operator=(const Scene&) = delete;

        SceneEntity* CreateEntity(const std::string& name = "Entity");
        bool DestroyEntity(EntityID id);

        SceneEntity* GetEntity(EntityID id) noexcept;
        const SceneEntity* GetEntity(EntityID id) const noexcept;

        bool SetParent(EntityID childID, EntityID parentID);
        bool RemoveParent(EntityID childID);

        void Clear() noexcept;

        std::size_t GetEntityCount() const noexcept;
        bool HasEntity(EntityID id) const noexcept;

        [[nodiscard]]
        const std::unordered_map<EntityID, std::unique_ptr<SceneEntity>>& GetEntities() const noexcept;
      

    private:

        bool IsDescendant(EntityID entityID, EntityID possibleAncestorID) const noexcept;

        std::unordered_map<EntityID, std::unique_ptr<SceneEntity>> m_entities;
        EntityID m_nextEntityID{ 1 };
    };
}
