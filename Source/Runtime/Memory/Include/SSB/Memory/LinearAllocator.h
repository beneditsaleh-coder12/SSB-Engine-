#pragma once

#include "MemoryAPI.h"

#include <cstddef>
#include <memory>

namespace SSB
{
    class SSB_MEMORY_API LinearAllocator
    {
    public:
        explicit LinearAllocator(std::size_t capacity);

        ~LinearAllocator() = default;

        LinearAllocator(const LinearAllocator&) = delete;
        LinearAllocator& operator=(const LinearAllocator&) = delete;

        LinearAllocator(LinearAllocator&&) noexcept = default;
        LinearAllocator&

            operator=(LinearAllocator&&) noexcept = default;

        void* Allocate(
            std::size_t size,
            std::size_t alignment = alignof(std::max_align_t)
        );

        void Reset() noexcept;

        std::size_t GetUsedMemory() const noexcept;

        std::size_t GetCapacity() const noexcept;

        std::size_t GetRemainingMemory() const noexcept;

    private:

        std::unique_ptr<std::byte[]> m_buffer;
        std::size_t m_capacity = 0;
        std::size_t m_offset = 0;
    };
}







