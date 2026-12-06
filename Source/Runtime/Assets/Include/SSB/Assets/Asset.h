#pragma once

#include "AssetAPI.h"
#include "AssetMetadata.h"

namespace SSB
{
    class SSB_ASSETS_API Asset
    {
    public:
        explicit Asset(const AssetMetadata& metadata);
        virtual ~Asset() = default;

        const AssetMetadata& GetMetadata() const noexcept;
        AssetHandle GetHandle() const noexcept;
        AssetType GetType() const noexcept;

    private:

        AssetMetadata m_metadata;
    };
}

