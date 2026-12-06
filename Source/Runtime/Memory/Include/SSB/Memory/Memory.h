#pragma once

#include "MemoryAPI.h"
#include "MemoryTag.h"

#include <cstddef>

namespace SSB
{
    class SSB_MEMORY_API Memory
    {
    public:
        static void* Allocate(
            std::size_t size,
            std::size_t alignment = alignof(std::max_align_t),
            MemoryTag tag = MemoryTag::Unknown
        );

        static void Free(void* memory) noexcept;

        static void* Reallocate(
            void* memory,
            std::size_t newSize,
            std::size_t alignment = alignof(std::max_align_t),

            MemoryTag tag = MemoryTag::Unknown
        );
    };
}


