#pragma once

#include <cstdint>
#include <cstddef>
#include <functional>

namespace SSB
{
    struct AssetHandle
    {
        std::uint64_t ID = 0;

        bool IsValid() const noexcept
        {
            return ID != 0;
        }

        explicit operator bool() const noexcept

        {
            return IsValid();
        }

        bool operator==(const AssetHandle&) const noexcept = default;
    };
}

namespace std
{
    template<>
    struct hash<SSB::AssetHandle>
    {
        std::size_t operator()(
            const SSB::AssetHandle& handle) const noexcept
        {
            return std::hash<std::uint64_t>{}(handle.ID);
        }

    };
}


