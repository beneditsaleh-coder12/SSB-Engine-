#include "../Include/SSB/Assets/Asset.h"

namespace SSB
{
    Asset::Asset(const AssetMetadata& metadata)
        : m_metadata(metadata)
    {
    }

    const AssetMetadata& Asset::GetMetadata() const noexcept
    {
        return m_metadata;
    }

    AssetHandle Asset::GetHandle() const noexcept
    {
        return m_metadata.Handle;

    }

    AssetType Asset::GetType() const noexcept
    {
        return m_metadata.Type;
    }
}




