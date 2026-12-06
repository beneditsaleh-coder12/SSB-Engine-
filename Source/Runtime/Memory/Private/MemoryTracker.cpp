#include "SSB/Memory/MemoryTracker.h"

#include <mutex>

namespace SSB
{
    namespace
    {
        MemoryStats g_stats;
        std::mutex g_mutex;
    }

    void MemoryTracker::RecordAllocation(std::size_t size)
    {
        std::lock_guard lock(g_mutex);

        g_stats.TotalAllocated += size;
        g_stats.CurrentUsage += size;
        ++g_stats.AllocationCount;

        if (g_stats.CurrentUsage > g_stats.PeakUsage)
            g_stats.PeakUsage =

            g_stats.CurrentUsage;
    }

    void MemoryTracker::RecordFree(std::size_t size)
    {
        std::lock_guard lock(g_mutex);

        g_stats.TotalFreed += size;

        if (g_stats.CurrentUsage >= size)
            g_stats.CurrentUsage -= size;
        else
            g_stats.CurrentUsage = 0;

        ++g_stats.FreeCount;
    }

    MemoryStats MemoryTracker::GetStats() noexcept

    {
        std::lock_guard lock(g_mutex);
        return g_stats;
    }

    void MemoryTracker::ResetStats() noexcept
    {
        std::lock_guard lock(g_mutex);
        g_stats = {};
    }
}
