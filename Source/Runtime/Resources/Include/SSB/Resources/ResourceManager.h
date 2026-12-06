#pragma once

#include "ResourcesAPI.h"
#include "Resource.h"
#include "ResourceCache.h"

#include "../../../../Assets/Include/SSB/Assets/AssetManager.h"

#include <filesystem>
#include <memory>
#include <type_traits>

namespace SSB
{
    class SSB_RESOURCES_API ResourceManager
    {
    public:
        explicit

            ResourceManager(AssetManager& assetManager);

        ~ResourceManager() = default;

        ResourceManager(const ResourceManager&) = delete;
        ResourceManager& operator=(const ResourceManager&) = delete;

        ResourceManager(ResourceManager&&) = delete;
        ResourceManager& operator=(ResourceManager&&) = delete;

        std::shared_ptr<Resource> Load(
            const std::filesystem::path& path,
            AssetType type
        );

        template<typename T>
        std::shared_ptr<T> Load(
            const std::filesystem::path& path,
            AssetType type
        )
        {
            static_assert(std::is_base_of_v<Asset, T>);

            auto asset = m_assetManager.Load<T>(path, type);

            if (!asset)
                return nullptr;

            const ResourceHandle handle{
                asset->GetHandle().ID
            };

            auto resource = m_cache.Get(handle);


            if (!resource)
            {
                resource = std::make_shared<Resource>(asset);
                m_cache.Add(resource);
            }

            return resource->GetAssetAs<T>();
        }

        [[nodiscard]]
        std::shared_ptr<Resource> Get(
            ResourceHandle handle
        ) const;

        template<typename T>
        [[nodiscard]]
        std::shared_ptr<T> Get(ResourceHandle handle) const
        {

            static_assert(std::is_base_of_v<Asset, T>);

            const auto resource = m_cache.Get(handle);

            if (!resource)
                return nullptr;

            return resource->GetAssetAs<T>();
        }

        bool Unload(ResourceHandle handle);

        void Clear();

        [[nodiscard]]
        bool IsLoaded(ResourceHandle handle) const;

        [[nodiscard]]

        std::size_t GetLoadedCount() const noexcept;

        [[nodiscard]]
        ResourceCache& GetCache() noexcept;

        [[nodiscard]]
        const ResourceCache& GetCache() const noexcept;

    private:
        AssetManager& m_assetManager;
        ResourceCache m_cache;
    };
}
