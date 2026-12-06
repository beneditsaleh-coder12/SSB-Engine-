#pragma once

#include "AssetAPI.h"
#include "Asset.h"
#include "AssetLoader.h"

#include <vector>
#include <cstddef>
#include <memory>

namespace SSB
{
    class SSB_ASSETS_API BinaryAsset final : public Asset
    {

    public:
        BinaryAsset(
            const AssetMetadata& metadata,
            std::vector<std::byte> data
        );

        const std::vector<std::byte>& GetData() const noexcept;

        std::size_t GetSize() const noexcept;

    private:
        std::vector<std::byte> m_data;
    };

    class SSB_ASSETS_API BinaryAssetLoader final : public AssetLoader
    {
    public:
        std::shared_ptr<Asset> Load(

            const AssetMetadata& metadata
        ) override;
    };
}


