#include "EditorScene.h"

#include <algorithm>
#include <utility>

namespace SSB::Editor
{
    namespace
    {
        const char* GetPrimitiveName(EditorPrimitiveType type)
        {
            switch (type)
            {
            case EditorPrimitiveType::Cube:
                return "Cube";

            case EditorPrimitiveType::Sphere:

                return "Sphere";

            case EditorPrimitiveType::Capsule:
                return "Capsule";

            case EditorPrimitiveType::Cylinder:
                return "Cylinder";

            case EditorPrimitiveType::Cone:
                return "Cone";

            case EditorPrimitiveType::Plane:
                return "Plane";

            default:
                return "Entity";
            }
        }
    }

    EditorScene::EditorScene(std::string

        name)
        : m_Name(std::move(name))
    {
    }

    const std::string& EditorScene::GetName() const noexcept
    {
        return m_Name;
    }

    void EditorScene::SetName(std::string name)
    {
        m_Name = std::move(name);
    }

    EntityID EditorScene::CreateEntity(const std::string& name)
    {
        const EntityID entityID =

            GenerateEntityID();

        EditorEntity entity;
        entity.ID = entityID;
        entity.Name = name;
        entity.PrimitiveType = EditorPrimitiveType::Empty;

        m_Entities.emplace(entityID, std::move(entity));
        m_EntityOrder.push_back(entityID);

        return entityID;
    }

    EntityID EditorScene::CreatePrimitive(EditorPrimitiveType type)
    {
        if (type == EditorPrimitiveType::Empty)
            return CreateEntity();


        const EntityID entityID = GenerateEntityID();

        EditorEntity entity;
        entity.ID = entityID;
        entity.Name = GetPrimitiveName(type);
        entity.PrimitiveType = type;
        // Primitive actors collide by default. A dynamic rigidbody remains an
        // explicit Inspector choice, while static primitives still block them.
        entity.Physics.ColliderEnabled = true;
        switch (type) {
        case EditorPrimitiveType::Plane: entity.Physics.ColliderType = EditorColliderType::Plane3D; break;
        case EditorPrimitiveType::Sphere: entity.Physics.ColliderType = EditorColliderType::Sphere3D; break;
        case EditorPrimitiveType::Capsule: entity.Physics.ColliderType = EditorColliderType::Capsule3D; break;
        case EditorPrimitiveType::Cylinder: entity.Physics.ColliderType = EditorColliderType::Cylinder3D; break;
        default: entity.Physics.ColliderType = EditorColliderType::Box3D; break;
        }

        m_Entities.emplace(entityID, std::move(entity));
        m_EntityOrder.push_back(entityID);

        return entityID;
    }

    bool EditorScene::DestroyEntity(EntityID entityID)
    {
        auto iterator = m_Entities.find(entityID);


        if (iterator == m_Entities.end())
            return false;

        // Les enfants deviennent des entités racines.
        for (EntityID childID : iterator->second.Children)
        {
            if (EditorEntity* child = GetEntity(childID))
                child->ParentID = 0;
        }

        // Retirer l'entité de son parent.
        if (iterator->second.ParentID != 0)
        {
            if (EditorEntity* parent =
                GetEntity(iterator->second.ParentID))
            {

                auto& children = parent->Children;

                children.erase(
                    std::remove(
                        children.begin(),
                        children.end(),
                        entityID
                    ),
                    children.end()
                );
            }
        }

        m_Entities.erase(iterator);

        m_EntityOrder.erase(
            std::remove(
                m_EntityOrder.begin(),
                m_EntityOrder.end(),
                entityID
            ),

            m_EntityOrder.end()
        );

        return true;
    }

    EditorEntity* EditorScene::GetEntity(EntityID entityID) noexcept
    {
        const auto iterator = m_Entities.find(entityID);

        if (iterator == m_Entities.end())
            return nullptr;

        return &iterator->second;
    }

    const EditorEntity* EditorScene::GetEntity(

        EntityID entityID
    ) const noexcept
    {
        const auto iterator = m_Entities.find(entityID);

        if (iterator == m_Entities.end())
            return nullptr;

        return &iterator->second;
    }

    bool EditorScene::HasEntity(EntityID entityID) const noexcept
    {
        return m_Entities.contains(entityID);
    }

    const std::vector<EntityID>&
        EditorScene::GetEntityOrder() const noexcept

    {
        return m_EntityOrder;
    }

    std::size_t EditorScene::GetEntityCount() const noexcept
    {
        return m_Entities.size();
    }

    EditorPhysicsWorldSettings& EditorScene::GetPhysicsWorldSettings() noexcept
    {
        return m_PhysicsWorldSettings;
    }

    const EditorPhysicsWorldSettings& EditorScene::GetPhysicsWorldSettings() const noexcept
    {
        return m_PhysicsWorldSettings;
    }

    void EditorScene::Clear()
    {
        m_Entities.clear();
        m_EntityOrder.clear();
        m_NextEntityID = 1;
        m_PhysicsWorldSettings = {};
        m_ShadowsEnabled = true;
    }

    EntityID EditorScene::GenerateEntityID() noexcept
    {
        while (m_NextEntityID == 0 ||

            m_Entities.contains(m_NextEntityID))
        {
            ++m_NextEntityID;
        }

        return m_NextEntityID++;
    }
}

