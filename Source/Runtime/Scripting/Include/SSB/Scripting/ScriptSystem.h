#pragma once

#include "ScriptingAPI.h"
#include "NativeScript.h"

#include <functional>
#include <cstdint>
#include <memory>
#include <string>
#include <type_traits>
#include <unordered_map>

namespace SSB { class Scene; class SceneEntity; }
class Engine;

namespace SSB::Scripting
{
    class SSB_SCRIPTING_API ScriptSystem
    {
    public:
        ScriptSystem() = default;
        ~ScriptSystem() = default;
        ScriptSystem(const ScriptSystem&) = delete;
        ScriptSystem& operator=(const ScriptSystem&) = delete;
        ScriptSystem(ScriptSystem&&) = delete;
        ScriptSystem& operator=(ScriptSystem&&) = delete;

        template<class T>
        bool Register(std::string className)
        {
            static_assert(std::is_base_of_v<NativeScript, T>,
                "Registered scripts must derive from SSB::Scripting::NativeScript");
            if (className.empty()) return false;
            m_Factories[std::move(className)] = [] {
                return std::make_unique<T>();
            };
            return true;
        }

        bool Unregister(const std::string& className);
        void Update(float deltaTime, Scene& scene, Engine& engine);
        void Shutdown(Scene& scene, Engine& engine) noexcept;
        [[nodiscard]] bool IsRegistered(const std::string& className) const noexcept;

    private:
        struct Instance
        {
            std::string ClassName;
            std::unique_ptr<NativeScript> Object;
        };
        void DestroyInstance(std::uint64_t entityID, Scene& scene, Engine& engine) noexcept;
        std::unordered_map<std::string, std::function<std::unique_ptr<NativeScript>()>> m_Factories;
        std::unordered_map<std::uint64_t, Instance> m_Instances;
    };
}
