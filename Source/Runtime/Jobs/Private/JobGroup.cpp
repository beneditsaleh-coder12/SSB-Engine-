#include "../Include/SSB/Jobs/JobGroup.h"

#include <atomic>
#include <condition_variable>
#include <mutex>

namespace SSB
{
    struct JobGroup::State
    {
        std::atomic<std::size_t> PendingJobs = 0;

        mutable std::mutex Mutex;
        mutable std::condition_variable Condition;
    };

    JobGroup::JobGroup()

        : m_state(std::make_shared<State>())
    {
    }

    JobGroup::~JobGroup() = default;

    void JobGroup::AddJob()
    {
        m_state->PendingJobs.fetch_add(
            1,
            std::memory_order_relaxed
        );
    }

    void JobGroup::CompleteJob()
    {
        const std::size_t remaining =
            m_state->PendingJobs.fetch_sub(
                1,
                std::memory_order_acq_rel
            ) - 1;


        if (remaining == 0)
            m_state->Condition.notify_all();
    }

    void JobGroup::Wait() const
    {
        std::unique_lock lock(m_state->Mutex);

        m_state->Condition.wait(lock, [this]()
            {
                return m_state->PendingJobs.load(
                    std::memory_order_acquire
                ) == 0;
            });
    }

    bool JobGroup::IsComplete() const noexcept
    {

        return m_state->PendingJobs.load(
            std::memory_order_acquire
        ) == 0;
    }

    std::size_t JobGroup::GetPendingCount() const noexcept
    {
        return m_state->PendingJobs.load(
            std::memory_order_relaxed
        );
    }
}
