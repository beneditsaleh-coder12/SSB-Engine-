#include "SSB/Scripting/ScriptSystem.h"

#include <SSB/Scene/Scene.h>
#include <SSB/Scene/SceneEntity.h>

#include <algorithm>
#include <exception>
#include <vector>

namespace SSB::Scripting
{
    bool ScriptSystem::Unregister(const std::string& className)
    {
        return m_Factories.erase(className) != 0;
    }

    bool ScriptSystem::IsRegistered(const std::string& className) const noexcept
    {
        return m_Factories.contains(className);
    }

    void ScriptSystem::DestroyInstance(std::uint64_t entityID, Scene& scene, Engine& engine) noexcept
    {
        const auto instance = m_Instances.find(entityID);
        if (instance == m_Instances.end()) return;
        if (SceneEntity* entity = scene.GetEntity(entityID))
        {
            try { instance->second.Object->OnDestroy(engine, *entity); }
            catch (...) { /* User script exceptions must not break engine shutdown. */ }
        }
        m_Instances.erase(instance);
    }

    void ScriptSystem::Update(float deltaTime, Scene& scene, Engine& engine)
    {
        std::vector<std::uint64_t> entityIDs;
        entityIDs.reserve(scene.GetEntityCount());
        for (const auto& [id, entity] : scene.GetEntities())
            if (entity && entity->Active && !entity->ScriptClassName.empty()) entityIDs.push_back(id);
        std::sort(entityIDs.begin(), entityIDs.end());

        for (const std::uint64_t id : entityIDs)
        {
            SceneEntity* entity = scene.GetEntity(id);
            if (!entity) continue;
            auto instance = m_Instances.find(id);
            if (instance != m_Instances.end() && instance->second.ClassName != entity->ScriptClassName)
            {
                DestroyInstance(id, scene, engine);
                instance = m_Instances.end();
            }
            if (instance == m_Instances.end())
            {
                const auto factory = m_Factories.find(entity->ScriptClassName);
                if (factory == m_Factories.end()) continue;
                std::unique_ptr<NativeScript> object;
                try { object = factory->second(); }
                catch (...) { continue; }
                Instance created{ entity->ScriptClassName, std::move(object) };
                if (!created.Object) continue;
                auto [createdAt, inserted] = m_Instances.emplace(id, std::move(created));
                if (!inserted) continue;
                try { createdAt->second.Object->OnCreate(engine, *entity); }
                catch (...) { m_Instances.erase(createdAt); continue; }
                entity = scene.GetEntity(id);
                if (!entity) { m_Instances.erase(id); continue; }
            }
            instance = m_Instances.find(id);
            entity = scene.GetEntity(id);
            if (instance == m_Instances.end() || !entity || !entity->Active) continue;
            try { instance->second.Object->OnUpdate(engine, *entity, deltaTime); }
            catch (...) { DestroyInstance(id, scene, engine); }
        }

        std::vector<std::uint64_t> staleInstances;
        for (const auto& [id, instance] : m_Instances)
        {
            const SceneEntity* entity = scene.GetEntity(id);
            if (!entity || !entity->Active || entity->ScriptClassName != instance.ClassName)
                staleInstances.push_back(id);
        }
        for (const std::uint64_t id : staleInstances) DestroyInstance(id, scene, engine);
    }

    void ScriptSystem::Shutdown(Scene& scene, Engine& engine) noexcept
    {
        while (!m_Instances.empty()) DestroyInstance(m_Instances.begin()->first, scene, engine);
    }
}
