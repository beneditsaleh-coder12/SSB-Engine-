#pragma once

#include "Asset.h"

#include <memory>

namespace SSB

{
    class SSB_ASSETS_API AssetLoader
    {
    public:
        virtual ~AssetLoader() = default;

        virtual std::shared_ptr<Asset> Load(
            const AssetMetadata& metadata
        ) = 0;
    };
}
