#pragma once

#include <cstddef>
#include <cstdint>

namespace SSB
{
    struct JobSystemStats
    {
        std::uint64_t SubmittedJobs = 0;
        std::uint64_t CompletedJobs = 0;
        std::uint64_t FailedJobs = 0;
        std::uint64_t CancelledJobs = 0;

        std::size_t QueuedJobs = 0;
        std::size_t ActiveJobs = 0;

        std::size_t WorkerCount = 0;
    };
}


