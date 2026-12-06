#pragma once
#include "AIAPI.h"
#include "../../../../Physics/Include/SSB/Physics/Math/Vector3.h"
#include "../../../../Scene/Include/SSB/Scene/SceneEntity.h"
#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <variant>
namespace SSB::AI {
using BlackboardValue=std::variant<bool,std::int64_t,double,SSB::EntityID,SSB::Physics::Vector3>;
class SSB_AI_API Blackboard {
public:
    void Set(std::string key,BlackboardValue value);
    bool Erase(const std::string& key) noexcept;
    void Clear() noexcept;
    [[nodiscard]] const BlackboardValue* Find(const std::string& key) const noexcept;
    [[nodiscard]] std::size_t GetSize() const noexcept { return m_values.size(); }
    template<class T> [[nodiscard]] std::optional<T> Get(const std::string& key) const {
        const auto* v=Find(key);if(!v)return std::nullopt;if(const auto* value=std::get_if<T>(v))return *value;return std::nullopt;
    }
private: std::unordered_map<std::string,BlackboardValue> m_values{};
};
}
