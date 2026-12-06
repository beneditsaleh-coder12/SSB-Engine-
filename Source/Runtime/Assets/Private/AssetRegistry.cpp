#include "../Include/SSB/Assets/AssetRegistry.h"

namespace SSB

{
    bool AssetRegistry::Register(const AssetMetadata& metadata)
    {
        if (!metadata.Handle.IsValid() ||
            metadata.Type == AssetType::Unknown ||
            metadata.Path.empty())
        {
            return false;
        }

        const std::string path =
            metadata.Path.lexically_normal().generic_string();

        if (m_assets.contains(metadata.Handle) ||
            m_paths.contains(path))
        {

            return false;
        }

        m_assets.emplace(metadata.Handle, metadata);
        m_paths.emplace(path, metadata.Handle);

        return true;
    }

    bool AssetRegistry::Unregister(AssetHandle handle)
    {
        const auto iterator = m_assets.find(handle);

        if (iterator == m_assets.end())
            return false;

        const std::string path =
            iterator->second.Path.lexically_normal().generic_string();

        m_paths.erase(path);
        m_assets.erase(iterator);

        return true;
    }

    const AssetMetadata* AssetRegistry::Find(
        AssetHandle handle) const
    {
        const auto iterator = m_assets.find(handle);

        if (iterator == m_assets.end())
            return nullptr;

        return &iterator->second;
    }

    AssetHandle AssetRegistry::FindByPath(
        const std::filesystem::path& path) const
    {
        const std::string normalized =
            path.lexically_normal().generic_string();

        const auto iterator = m_paths.find(normalized);

        if (iterator == m_paths.end())
            return {};

        return iterator->second;
    }

    bool

        AssetRegistry::Contains(AssetHandle handle) const
    {
        return m_assets.contains(handle);
    }

    void AssetRegistry::Clear()
    {
        m_assets.clear();
        m_paths.clear();
    }
}

