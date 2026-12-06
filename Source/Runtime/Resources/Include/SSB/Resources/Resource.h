#pragma once

#include "ResourcesAPI.h"
#include "ResourceHandle.h"
#include "ResourceTypes.h"

#include "../../../../Assets/Include/SSB/Assets/Asset.h"

#include <memory>


namespace SSB
{
    class SSB_RESOURCES_API Resource
    {
    public:
        explicit Resource(std::shared_ptr<Asset> asset);

        ~Resource() = default;

        [[nodiscard]]
        ResourceHandle GetHandle() const noexcept;

        [[nodiscard]]
        AssetType GetType() const noexcept;

        [[nodiscard]]
        ResourceState GetState() const noexcept;


        [[nodiscard]]
        const std::shared_ptr<Asset>& GetAsset() const noexcept;

        template<typename T>
        [[nodiscard]]
        std::shared_ptr<T> GetAssetAs() const
        {
            return std::dynamic_pointer_cast<T>(m_asset);
        }

        [[nodiscard]]
        bool IsValid() const noexcept;

    private:
        std::shared_ptr<Asset> m_asset;
        ResourceState m_state = ResourceState::Unloaded;
    };

}
