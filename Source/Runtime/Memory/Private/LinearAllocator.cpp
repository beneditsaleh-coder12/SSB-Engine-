#include "SSB/Memory/LinearAllocator.h"

#include <memory>
#include <cstdint>

namespace SSB
{


    LinearAllocator::LinearAllocator(std::size_t capacity)
        : m_buffer(std::make_unique<std::byte[]>(capacity)),
        m_capacity(capacity)
    {
    }

    void* LinearAllocator::Allocate(
        std::size_t size,
        std::size_t alignment)
    {
        if (size == 0 || alignment == 0 ||
            (alignment & (alignment - 1)) != 0)
        {
            return nullptr;
        }

        if (m_offset > m_capacity)
            return nullptr;


        void* pointer = m_buffer.get() + m_offset;
        std::size_t space = m_capacity - m_offset;

        void* aligned = std::align(
            alignment,
            size,
            pointer,
            space
        );

        if (!aligned)
            return nullptr;

        const auto base =
            reinterpret_cast<std::uintptr_t>(m_buffer.get());

        const auto address =
            reinterpret_cast<std::uintptr_t>(aligned);

        m_offset = static_cast<std::size_t>(
            address - base
            ) + size;

        return aligned;
    }

    void LinearAllocator::Reset() noexcept
    {
        m_offset = 0;
    }

    std::size_t LinearAllocator::GetUsedMemory() const noexcept
    {
        return m_offset;

    }

    std::size_t LinearAllocator::GetCapacity() const noexcept
    {
        return m_capacity;
    }

    std::size_t LinearAllocator::GetRemainingMemory() const noexcept
    {
        return m_capacity - m_offset;
    }
}
