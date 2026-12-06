#include "../Include/SSB/Resources/Resource.h"

#include <utility>

namespace SSB
{
    Resource::Resource(std::shared_ptr<Asset> asset)
        : m_asset(std::move(asset))
    {
        m_state = m_asset
            ? ResourceState::Loaded
            : ResourceState::Failed;
    }

    ResourceHandle Resource::GetHandle() const noexcept

    {
        if (!m_asset)
            return {};

        return {
            m_asset->GetHandle().ID
        };
    }

    AssetType Resource::GetType() const noexcept
    {
        if (!m_asset)
            return AssetType::Unknown;

        return m_asset->GetType();
    }

    ResourceState Resource::GetState() const noexcept
    {

        return m_state;
    }

    const std::shared_ptr<Asset>& Resource::GetAsset() const noexcept
    {
        return m_asset;
    }

    bool Resource::IsValid() const noexcept
    {
        return m_asset != nullptr &&
            m_state == ResourceState::Loaded;
    }
}
