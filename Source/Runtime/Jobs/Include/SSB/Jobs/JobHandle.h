#pragma once

#include "JobsAPI.h"

#include <future>
#include <utility>

namespace SSB
{
    template<typename T>
    class JobHandle
    {
    public:
        JobHandle() = default;

        explicit JobHandle(std::shared_future<T> future)
            : m_future(std::move(future))
        {
        }

        bool IsValid() const noexcept
        {

            return m_future.valid();
        }

        void Wait() const
        {
            if (m_future.valid())
                m_future.wait();
        }

        template<typename Rep, typename Period>
        std::future_status WaitFor(
            const std::chrono::duration<Rep, Period>& duration
        ) const
        {
            if (!m_future.valid())
                return std::future_status::deferred;

            return m_future.wait_for(duration);
        }


        T Get() const
        {
            return m_future.get();
        }

    private:
        std::shared_future<T> m_future;
    };
}


