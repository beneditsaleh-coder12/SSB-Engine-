#pragma once

#include "AssetAPI.h"
#include "AssetRegistry.h"
#include "AssetLoader.h"

#include <unordered_map>
#include <memory>
#include <string>
#include <type_traits>
#include <cstdint>
#include <filesystem>

namespace SSB
{
    class SSB_ASSETS_API AssetManager
    {
    public:
        AssetManager() = default;
        ~AssetManager() = default;

        bool RegisterLoader(
            AssetType type,
            std::shared_ptr<AssetLoader> loader
        );

        std::shared_ptr<Asset> LoadAsset(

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

            return std::dynamic_pointer_cast<T>(
                LoadAsset(path, type)
            );
        }

        template<typename T>
        std::shared_ptr<T> Get(AssetHandle

            handle) const
        {
            static_assert(std::is_base_of_v<Asset, T>);

            const auto iterator = m_loadedAssets.find(handle);

            if (iterator == m_loadedAssets.end())
                return nullptr;

            return std::dynamic_pointer_cast<T>(iterator->second);
        }

        bool Unload(AssetHandle handle);

        void Clear();

        AssetHandle FindHandle(

            const std::filesystem::path& path
        ) const;

        const AssetRegistry& GetRegistry() const noexcept;

    private:
        std::string NormalizePath(
            const std::filesystem::path& path
        ) const;

        AssetHandle GenerateHandle();

    private:
        AssetRegistry m_registry;

        std::unordered_map<
            AssetType,
            std::shared_ptr<AssetLoader>
        > m_loaders;

        std::unordered_map<
            AssetHandle,
            std::shared_ptr<Asset>
        > m_loadedAssets;

        std::unordered_map<
            std::string,
            AssetHandle
        > m_pathHandles;

        std::uint64_t m_nextHandle = 1;
    };
}
