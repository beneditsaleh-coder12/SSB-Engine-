#pragma once

#include "ResourcesAPI.h"
#include "Resource.h"

#include <unordered_map>
#include <memory>
#include <cstddef>

namespace SSB

{
    class SSB_RESOURCES_API ResourceCache
    {
    public:
        ResourceCache() = default;
        ~ResourceCache() = default;

        bool Add(const std::shared_ptr<Resource>& resource);

        [[nodiscard]]
        std::shared_ptr<Resource> Get(ResourceHandle handle) const;

        bool Remove(ResourceHandle handle);

        void Clear() noexcept;

        [[nodiscard]]
        bool Contains(ResourceHandle

            handle) const;

        [[nodiscard]]
        std::size_t GetSize() const noexcept;

    private:
        std::unordered_map<
            ResourceHandle,
            std::shared_ptr<Resource>
        > m_resources;
    };
}
