#pragma once

#include "MemoryAPI.h"
#include "MemoryStats.h"

#include <cstddef>

namespace SSB
{
    class SSB_MEMORY_API MemoryTracker
    {
    public:
        static void RecordAllocation(std::size_t size);

        static void RecordFree(std::size_t size);

        static MemoryStats GetStats() noexcept;

        static void ResetStats() noexcept;
    };
}






