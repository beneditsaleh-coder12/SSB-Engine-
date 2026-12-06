#pragma once
#include "CoreAPI.h"
#include <typeindex>
#include <unordered_map>
#include <mutex>

namespace SSB::Core {
// Non-owning service locator for runtime modules. Services remain owned by Engine.
class SSB_CORE_API ServiceRegistry final {
public:
    template<class T> void Register(T& service) { RegisterRaw(std::type_index(typeid(T)), &service); }
    template<class T> [[nodiscard]] T* Get() const { return static_cast<T*>(GetRaw(std::type_index(typeid(T)))); }
    template<class T> void Remove() { RemoveRaw(std::type_index(typeid(T))); }
    void Clear() noexcept;
    [[nodiscard]] std::size_t GetServiceCount() const noexcept;
private:
    void RegisterRaw(std::type_index type, void* service);
    [[nodiscard]] void* GetRaw(std::type_index type) const;
    void RemoveRaw(std::type_index type);
    mutable std::mutex m_Mutex;
    std::unordered_map<std::type_index, void*> m_Services;
};
}
