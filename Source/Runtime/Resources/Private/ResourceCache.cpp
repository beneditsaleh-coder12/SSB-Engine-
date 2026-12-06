#include"../Include/SSB/Resources/ResourceCache.h"

namespace SSB
{
    bool ResourceCache::Add(
        const std::shared_ptr<Resource>& resource
    )
    {
        if (!resource || !resource->IsValid())
            return false;

        const ResourceHandle handle = resource->GetHandle();

        if (!handle.IsValid())
            return false;

        const auto [iterator, inserted] =
            m_resources.emplace(handle, resource);

        return inserted;
    }

    std::shared_ptr<Resource> ResourceCache::Get(
        ResourceHandle handle
    ) const
    {
        const auto iterator = m_resources.find(handle);

        if (iterator == m_resources.end())
            return nullptr;

        return iterator->second;
    }

    bool ResourceCache::Remove(ResourceHandle handle)
    {
        return m_resources.erase(handle) > 0;
    }

    void ResourceCache::Clear() noexcept
    {
        m_resources.clear();
    }

    bool ResourceCache::Contains(ResourceHandle handle) const
    {
        return m_resources.contains(handle);
    }


    std::size_t ResourceCache::GetSize() const noexcept
    {
        return m_resources.size();
    }
}


