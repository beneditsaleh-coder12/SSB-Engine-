#include "../Include/SSB/Assets/AssetManager.h"

#include <utility>


namespace SSB
{
    bool AssetManager::RegisterLoader(
        AssetType type,
        std::shared_ptr<AssetLoader> loader)
    {
        if (type == AssetType::Unknown || !loader)
            return false;

        m_loaders[type] = std::move(loader);

        return true;
    }

    std::shared_ptr<Asset> AssetManager::LoadAsset(
        const std::filesystem::path& path,
        AssetType type)
    {

        if (path.empty() || type == AssetType::Unknown)
            return nullptr;

        const std::string normalized = NormalizePath(path);

        const auto cached = m_pathHandles.find(normalized);

        if (cached != m_pathHandles.end())
        {
            const auto loaded = m_loadedAssets.find(cached->second);

            if (loaded != m_loadedAssets.end())
            {
                if (loaded->second->GetType() != type)
                    return nullptr;

                return loaded->second;
            }
        }

        const auto loader = m_loaders.find(type);

        if (loader == m_loaders.end())
            return nullptr;

        AssetMetadata metadata;
        metadata.Handle = GenerateHandle();
        metadata.Type = type;
        metadata.Path = path.lexically_normal();

        std::shared_ptr<Asset> asset =
            loader->second->Load(metadata);

        if (!asset)
            return nullptr;


        if (!m_registry.Register(metadata))
            return nullptr;

        m_loadedAssets.emplace(metadata.Handle, asset);
        m_pathHandles.emplace(normalized, metadata.Handle);

        return asset;
    }

    bool AssetManager::Unload(AssetHandle handle)
    {
        const auto iterator = m_loadedAssets.find(handle);

        if (iterator == m_loadedAssets.end())

            return false;

        const std::string path =
            NormalizePath(iterator->second->GetMetadata().Path);

        m_loadedAssets.erase(iterator);
        m_pathHandles.erase(path);
        m_registry.Unregister(handle);

        return true;
    }

    void AssetManager::Clear()
    {
        m_loadedAssets.clear();
        m_pathHandles.clear();
        m_registry.Clear();
    }

    AssetHandle

        AssetManager::FindHandle(
            const std::filesystem::path& path) const
    {
        return m_registry.FindByPath(path);
    }

    const AssetRegistry& AssetManager::GetRegistry() const noexcept
    {
        return m_registry;
    }

    std::string AssetManager::NormalizePath(
        const std::filesystem::path& path) const
    {
        return path.lexically_normal().generic_string();

    }

    AssetHandle AssetManager::GenerateHandle()
    {
        return AssetHandle{ m_nextHandle++ };
    }
}
