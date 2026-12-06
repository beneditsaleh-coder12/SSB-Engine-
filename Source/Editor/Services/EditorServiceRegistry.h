#pragma once

#include <memory>
#include <stdexcept>
#include <typeindex>
#include <unordered_map>

namespace SSB::Editor
{
    class EditorServiceRegistry
    {
    public:
        template<typename T>
        void Register(std::shared_ptr<T> service)
        {
            if (!service)
                throw std::invalid_argument("Cannot register a null service.");


            m_Services.insert_or_assign(
                std::type_index(typeid(T)),
                std::move(service)
            );
        }

        template<typename T>
        [[nodiscard]]
        std::shared_ptr<T> Get() const
        {
            const auto iterator =
                m_Services.find(std::type_index(typeid(T)));

            if (iterator == m_Services.end())
                return nullptr;

            return std::static_pointer_cast<T>(iterator->second);

        }

        template<typename T>
        [[nodiscard]]
        bool Contains() const
        {
            return m_Services.contains(std::type_index(typeid(T)));
        }

        template<typename T>
        void Remove()
        {
            m_Services.erase(std::type_index(typeid(T)));
        }

        void Clear() noexcept
        {

            m_Services.clear();
        }

        [[nodiscard]]
        std::size_t GetServiceCount() const noexcept
        {
            return m_Services.size();
        }

    private:
        std::unordered_map<std::type_index, std::shared_ptr<void>>
            m_Services;
    };
}
