#pragma once

#include <cstdint>
#include <cstddef>
#include <functional>

namespace SSB
{
    struct ResourceHandle
    {
        std::uint64_t ID = 0;

        [[nodiscard]]
        bool IsValid() const noexcept
        {
            return ID != 0;
        }

        explicit operator bool() const noexcept
        {

            return IsValid();
        }

        bool operator==(const ResourceHandle&) const noexcept = default;
    };
}

namespace std
{
    template<>
    struct hash<SSB::ResourceHandle>
    {
        std::size_t operator()(
            const SSB::ResourceHandle& handle
            ) const noexcept
        {
            return std::hash<std::uint64_t>{}(handle.ID);
        }

    };
}

