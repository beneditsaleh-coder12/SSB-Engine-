#include "../Include/SSB/Assets/BinaryAssets.h"

#include <fstream>
#include <utility>

namespace SSB
{
    BinaryAsset::BinaryAsset(
        const AssetMetadata& metadata,
        std::vector<std::byte> data
    )
        : Asset(metadata),
        m_data(std::move(data))
    {
    }

    const std::vector<std::byte>&
        BinaryAsset::GetData() const noexcept
    {

        return m_data;
    }

    std::size_t BinaryAsset::GetSize() const noexcept
    {
        return m_data.size();
    }

    std::shared_ptr<Asset> BinaryAssetLoader::Load(
        const AssetMetadata& metadata)
    {
        std::ifstream file(
            metadata.Path,
            std::ios::binary | std::ios::ate
        );

        if (!file.is_open())
            return nullptr;

        const std::streamsize size = file.tellg();

        if (size < 0)
            return nullptr;

        std::vector<std::byte> data(
            static_cast<std::size_t>(size)
        );

        file.seekg(0, std::ios::beg);

        if (size > 0 &&
            !file.read(
                reinterpret_cast<char*>(data.data()),
                size
            ))
        {
            return nullptr;
        }

        return std::make_shared<BinaryAsset>(
            metadata,
            std::move(data)
        );
    }
}






