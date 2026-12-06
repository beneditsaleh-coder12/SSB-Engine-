#pragma once

#include "JobsAPI.h"

#include <cstddef>
#include <memory>

namespace SSB
{
    class JobSystem;

    class SSB_JOBS_API JobGroup
    {
    public:
        JobGroup();
        ~JobGroup();

        JobGroup(const JobGroup&)

            noexcept = default;
        JobGroup& operator=(const JobGroup&) noexcept = default;

        void Wait() const;

        bool IsComplete() const noexcept;

        std::size_t GetPendingCount() const noexcept;

    private:
        struct State;

        void AddJob();
        void CompleteJob();

        std::shared_ptr<State> m_state;

        friend class JobSystem;
    };

}



