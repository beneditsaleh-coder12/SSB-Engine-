#include "../Include/SSB/Jobs/JobSystem.h"

#include <algorithm>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>
#include <utility>
#include <exception>

namespace SSB
{
    struct JobSystem::Impl
    {
        struct QueuedJob

        {
            std::function<void()> Function;
            JobPriority Priority = JobPriority::Normal;
            std::uint64_t Sequence = 0;
        };

        struct CompareJobs
        {
            bool operator()(
                const QueuedJob& a,
                const QueuedJob& b
                ) const noexcept
            {
                if (a.Priority != b.Priority)
                {
                    return static_cast<unsigned>(a.Priority)
                        < static_cast<unsigned>(b.Priority);
                }


                // À priorité égale, les tâches les plus anciennes
                // passent en premier.
                return a.Sequence > b.Sequence;
            }
        };

        explicit Impl(std::size_t capacity)
            : Queue(
                CompareJobs{},
                CreateStorage(capacity)
            )
        {
        }

        static std::vector<QueuedJob> CreateStorage(
            std::size_t capacity)
        {
            std::vector<QueuedJob> storage;

            storage.reserve(capacity);
            return storage;
        }

        mutable std::mutex Mutex;

        std::condition_variable WorkCondition;
        std::condition_variable IdleCondition;

        std::priority_queue<
            QueuedJob,
            std::vector<QueuedJob>,
            CompareJobs
        > Queue;

        std::vector<std::thread> Workers;

        std::uint64_t NextSequence = 0;

        std::size_t ActiveJobs = 0;

        std::uint64_t SubmittedJobs = 0;
        std::uint64_t CompletedJobs = 0;
        std::uint64_t FailedJobs = 0;
        std::uint64_t CancelledJobs = 0;

        bool Stopping = false;
    };

    JobSystem::JobSystem(const JobSystemConfig& config)
        : m_impl(
            std::make_unique<Impl>(
                config.InitialQueueCapacity
            )
        )
    {
        std::size_t workerCount = config.WorkerCount;

        if (workerCount == 0)
        {

            workerCount = std::thread::hardware_concurrency();

            if (workerCount == 0)
                workerCount = 1;
        }

        m_impl->Workers.reserve(workerCount);

        try
        {
            for (std::size_t i = 0; i < workerCount; ++i)
            {
                m_impl->Workers.emplace_back(
                    [this]()
                    {
                        while (true)
                        {
                            Impl::QueuedJob job;


                            {
                                std::unique_lock lock(
                                    m_impl->Mutex
                                );

                                m_impl->WorkCondition.wait(
                                    lock,
                                    [this]()
                                    {
                                        return m_impl->Stopping ||
                                            !m_impl->Queue.empty();
                                    }
                                );

                                if (
                                    m_impl->Stopping &&
                                    m_impl -> Queue.empty()
                                    )
                                {
                                    return;
                                }

                                job = m_impl->Queue.top();
                                m_impl->Queue.pop();

                                ++m_impl->ActiveJobs;
                            }

                            bool failed = false;

                            try
                            {
                                job.Function();
                            }
                            catch (...)
                            {

                                failed = true;
                            }

                            {
                                std::lock_guard lock(
                                    m_impl->Mutex
                                );

                                --m_impl->ActiveJobs;

                                if (failed)
                                    ++m_impl->FailedJobs;
                                else
                                    ++m_impl->CompletedJobs;

                                if (
                                    m_impl->Queue.empty() &&
                                    m_impl->ActiveJobs == 0

                                    )
                                {
                                    m_impl->IdleCondition.notify_all();
                                }
                            }
                        }
                    }
                );
            }
        }
        catch (...)
        {
            {
                std::lock_guard lock(m_impl->Mutex);
                m_impl->Stopping = true;
            }

            m_impl->WorkCondition.notify_all();

            for (auto& worker : m_impl->Workers)
            {
                if (worker.joinable())
                    worker.join();
            }

            throw;
        }
    }

    JobSystem::~JobSystem()
    {
        Shutdown(JobShutdownMode::Drain);
    }

    void JobSystem::Enqueue(
        std::function<void()> function,
        JobPriority priority)
    {
        if (!function)

            throw std::invalid_argument(
                "Cannot enqueue an empty job."
            );

        {
            std::lock_guard lock(m_impl->Mutex);

            if (m_impl->Stopping)
                throw std::runtime_error(
                    "JobSystem is stopped."
                );

            Impl::QueuedJob job;

            job.Function = std::move(function);
            job.Priority = priority;
            job.Sequence = m_impl->NextSequence++;

            m_impl -> Queue.push(std::move(job));

++m_impl->SubmittedJobs;
        }

        m_impl->WorkCondition.notify_one();
    }

    void JobSystem::WaitIdle() const
    {
        std::unique_lock lock(m_impl->Mutex);

        m_impl->IdleCondition.wait(
            lock,
            [this]()
            {
                return m_impl->Queue.empty() &&
                    m_impl->ActiveJobs == 0;
            }
        );
    }


    void JobSystem::Shutdown(JobShutdownMode mode)
    {
        if (!m_impl)
            return;

        {
            std::lock_guard lock(m_impl->Mutex);

            if (m_impl->Stopping)
                return;

            m_impl->Stopping = true;

            if (mode == JobShutdownMode::CancelPending)
            {
                m_impl->CancelledJobs +=

                    m_impl->Queue.size();

                decltype(m_impl->Queue) emptyQueue;
                m_impl->Queue.swap(emptyQueue);
            }
        }

        m_impl->WorkCondition.notify_all();

        for (auto& worker : m_impl->Workers)
        {
            if (worker.joinable())
                worker.join();
        }

        m_impl->Workers.clear();

        {
            std::lock_guard lock(m_impl -> Mutex);
m_impl->IdleCondition.notify_all();
        }
    }

    bool JobSystem::IsRunning() const noexcept
    {
        if (!m_impl)
            return false;

        std::lock_guard lock(m_impl->Mutex);
        return !m_impl->Stopping;
    }

    std::size_t JobSystem::GetWorkerCount() const noexcept
    {
        if (!m_impl)
            return 0;


        return m_impl->Workers.size();
    }

    JobSystemStats JobSystem::GetStats() const
    {
        JobSystemStats stats;

        std::lock_guard lock(m_impl->Mutex);

        stats.SubmittedJobs = m_impl->SubmittedJobs;
        stats.CompletedJobs = m_impl->CompletedJobs;
        stats.FailedJobs = m_impl->FailedJobs;
        stats.CancelledJobs = m_impl->CancelledJobs;

        stats.QueuedJobs = m_impl -> Queue.size();
stats.ActiveJobs = m_impl->ActiveJobs;
stats.WorkerCount = m_impl->Workers.size();

return stats;
    }
}
