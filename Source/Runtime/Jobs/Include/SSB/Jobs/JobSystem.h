#pragma once

#include "JobsAPI.h"
#include "JobPriority.h"
#include "JobSystemConfig.h"
#include "JobSystemStats.h"
#include "JobHandle.h"
#include "JobGroup.h"


#include <cstddef>
#include <cstdint>
#include <functional>
#include <future>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>
#include <stdexcept>

namespace SSB
{
    class SSB_JOBS_API JobSystem
    {
    public:
        explicit JobSystem(
            const JobSystemConfig& config = {}
        );

        ~JobSystem();


        JobSystem(const JobSystem&) = delete;
        JobSystem& operator=(const JobSystem&) = delete;

        JobSystem(JobSystem&&) = delete;
        JobSystem& operator=(JobSystem&&) = delete;

        // Soumettre une tâche avec une valeur de retour.
        template<typename Function, typename... Args>
        auto Submit(
            Function&& function,
            Args&&... args
        )
        {
            using Result = std::invoke_result_t<Function,Args...>;

            auto task =
                std::make_shared<std::packaged_task<Result()>>(
                    [
                        callable = std::bind(
                            std::forward<Function>(function),
                            std::forward<Args>(args)...
                        )
                    ]() mutable
                    {
                        return callable();
                    }
                            );

            std::shared_future<Result> future =
                task->get_future().share();


            Enqueue(
                [task]()
                {
                    (*task)();
                },
                JobPriority::Normal
            );

            return JobHandle<Result>(std::move(future));
        }

        // Soumettre une tâche avec une priorité.
        template<typename Function, typename... Args>
        auto SubmitWithPriority(
            JobPriority priority,
            Function&& function,
            Args&&... args

        )
        {
            using Result = std::invoke_result_t<
                Function,
                Args...
            >;

            auto task =
                std::make_shared<std::packaged_task<Result()>>(
                    [
                        callable = std::bind(
                            std::forward<Function>(function),
                            std::forward<Args>(args)...
                        )
                    ]() mutable
                    {
                        return callable();
                    }

                            );

            std::shared_future<Result> future =
                task->get_future().share();

            Enqueue(
                [task]()
                {
                    (*task)();
                },
                priority
            );

            return JobHandle<Result>(std::move(future));
        }

        // Soumettre une tâche appartenant à un groupe.
        template<typename Function, typename... Args>

        auto SubmitToGroup(
            JobGroup& group,
            Function&& function,
            Args&&... args
        )
        {
            using Result = std::invoke_result_t<
                Function,
                Args...
            >;

            auto task =
                std::make_shared<std::packaged_task<Result()>>(
                    [
                        callable = std::bind(
                            std::forward<Function>(function),
                            std::forward<Args>(args)...
                        )

                    ]() mutable
                    {
                        return callable();
                    }
                            );

            std::shared_future<Result> future =
                task->get_future().share();

            group.AddJob();

            try
            {
                Enqueue(
                    [&group, task]()
                    {
                        (*task)();
                        group.CompleteJob();
                    },
                    JobPriority::Normal
                );

            }
            catch (...)
            {
                group.CompleteJob();
                throw;
            }

            return JobHandle<Result>(std::move(future));
        }

        // Exécuter une plage de valeurs en plusieurs tâches.
        template<typename Index, typename Function>
        void ParallelFor(
            Index begin,
            Index end,
            Function&& function,
            std::size_t grainSize = 64
        )

        {
            if (end <= begin)
                return;

            if (grainSize == 0)
                throw std::invalid_argument(
                    "ParallelFor grainSize cannot be zero."
                );

            using Callable = std::decay_t<Function>;

            auto sharedFunction =
                std::make_shared<Callable>(
                    std::forward<Function>(function)
                );

            std::vector<JobHandle<void>> handles;


            Index current = begin;

            while (current < end)
            {
                const Index chunkBegin = current;

                const Index remaining = end - current;

                const Index chunkLength =
                    remaining < static_cast<Index>(grainSize)
                    ? remaining
                    : static_cast<Index>(grainSize);

                const Index chunkEnd = current + chunkLength;

                handles.push_back(
                    Submit(

                        [sharedFunction, chunkBegin, chunkEnd]()
                        {
                            for (
                                Index i = chunkBegin;
                                i < chunkEnd;
                                ++i
                                )
                            {
                                std::invoke(*sharedFunction, i);
                            }
                        }
                    )
                );

                current = chunkEnd;
            }

            // Get() propage aussi les exceptions des tâches.

            for (const auto& handle : handles)
                handle.Get();
        }

        void WaitIdle() const;

        void Shutdown(
            JobShutdownMode mode = JobShutdownMode::Drain
        );

        bool IsRunning() const noexcept;

        std::size_t GetWorkerCount() const noexcept;

        JobSystemStats GetStats() const;

    private:
        struct Impl;

        void Enqueue(
            std::function<void()> function,
            JobPriority priority
        );

        std::unique_ptr<Impl> m_impl;
    };
}

