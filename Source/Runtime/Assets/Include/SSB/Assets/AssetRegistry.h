#pragma once

#include "AssetAPI.h"
#include "AssetMetadata.h"

#include <unordered_map>
#include <string>

namespace SSB
{
    class SSB_ASSETS_API AssetRegistry
    {
    public:
        bool Register(const AssetMetadata& metadata);

        bool Unregister(AssetHandle handle);

        const AssetMetadata*

            Find(AssetHandle handle) const;

        AssetHandle FindByPath(
            const std::filesystem::path& path
        ) const;

        bool Contains(AssetHandle handle) const;

        void Clear();

    private:
        std::unordered_map<AssetHandle, AssetMetadata> m_assets;
        std::unordered_map<std::string, AssetHandle> m_paths;
    };
}
