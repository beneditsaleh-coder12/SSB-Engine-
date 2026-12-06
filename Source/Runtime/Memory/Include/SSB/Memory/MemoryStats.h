#pragma once

#include <cstddef>
#include <cstdint>

namespace SSB
{
    struct MemoryStats
    {
        std::size_t TotalAllocated = 0;
        std::size_t TotalFreed = 0;
        std::size_t CurrentUsage = 0;
        std::size_t PeakUsage = 0;
        std::uint64_t AllocationCount = 0;

        std::uint64_t FreeCount = 0;
    };
}
