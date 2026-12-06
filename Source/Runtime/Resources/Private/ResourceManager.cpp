#include"../Include/SSB/Resources/ResourceManager.h"

namespace SSB
{
    ResourceManager::ResourceManager(AssetManager& assetManager)
        : m_assetManager(assetManager)
    {
    }

    std::shared_ptr<Resource> ResourceManager::Load(
        const std::filesystem::path& path,
        AssetType type
    )
    {
        auto asset = m_assetManager.LoadAsset(path, type);

        if (!asset)
            return nullptr;

        const ResourceHandle handle{
            asset->GetHandle().ID
        };

        auto resource = m_cache.Get(handle);

        if (resource)
            return resource;

        resource = std::make_shared<Resource>(asset);

        if (!m_cache.Add(resource))
            return nullptr;

        return resource;
    }

    std::shared_ptr<Resource> ResourceManager::Get(
        ResourceHandle handle
    ) const
    {
        return m_cache.Get(handle);
    }

    bool ResourceManager::Unload(ResourceHandle handle)
    {
        if (!handle.IsValid())
            return false;

        const bool removed = m_cache.Remove(handle);

        const bool assetUnloaded =
            m_assetManager.Unload(AssetHandle{ handle.ID });

        return removed || assetUnloaded;
    }

    void ResourceManager::Clear()
    {
        m_cache.Clear();
    }

    bool ResourceManager::IsLoaded(ResourceHandle handle) const
    {
        const auto resource = m_cache.Get(handle);

        return resource && resource->IsValid();
    }

    std::size_t

        ResourceManager::GetLoadedCount() const noexcept
    {
        return m_cache.GetSize();
    }

    ResourceCache& ResourceManager::GetCache() noexcept
    {
        return m_cache;
    }

    const ResourceCache& ResourceManager::GetCache() const noexcept
    {
        return m_cache;
    }
}