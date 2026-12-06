#include "SSB/Memory/Memory.h"
#include "SSB/Memory/MemoryTracker.h"

#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <limits>
#include <algorithm>

namespace SSB
{
    namespace
    {
        struct AllocationHeader
        {
            void* OriginalPointer;
            std::size_t Size;
            MemoryTag Tag;
        };


        bool IsPowerOfTwo(std::size_t value)
        {
            return value != 0 && (value & (value - 1)) == 0;
        }
    }

    void* Memory::Allocate(
        std::size_t size,
        std::size_t alignment,
        MemoryTag tag)
    {
        if (size == 0 || !IsPowerOfTwo(alignment))
            return nullptr;

        alignment = std::max(alignment, alignof(AllocationHeader));

        constexpr std::size_t headerSize =

            sizeof(AllocationHeader);

        if (size > std::numeric_limits<std::size_t>::max()
            - headerSize - (alignment - 1))
        {
            return nullptr;
        }

        const std::size_t totalSize =
            size + headerSize + alignment - 1;

        void* original = std::malloc(totalSize);

        if (!original)
            return nullptr;

        const auto start =
            reinterpret_cast<std::uintptr_t>(original) + headerSize;


        const auto aligned =
            (start + alignment - 1) & ~(alignment - 1);

        auto* header = reinterpret_cast<AllocationHeader*>(
            aligned - headerSize
            );

        header->OriginalPointer = original;
        header->Size = size;
        header->Tag = tag;

        void* result = reinterpret_cast<void*>(aligned);

        MemoryTracker::RecordAllocation(size);

        return result;

    }

    void Memory::Free(void* memory) noexcept
    {
        if (!memory)
            return;

        auto* header = reinterpret_cast<AllocationHeader*>(
            reinterpret_cast<std::uintptr_t>(memory)
            - sizeof(AllocationHeader)
            );

        MemoryTracker::RecordFree(header->Size);

        std::free(header->OriginalPointer);
    }

    void* Memory::Reallocate(
        void* memory,
        std::size_t newSize,
        std::size_t alignment,
        MemoryTag tag)
    {
        if (!memory)
            return Allocate(newSize, alignment, tag);

        if (newSize == 0)
        {
            Free(memory);
            return nullptr;
        }

        auto* oldHeader = reinterpret_cast<AllocationHeader*>(
            reinterpret_cast<std::uintptr_t>(memory)
            - sizeof(AllocationHeader)

            );

        const std::size_t oldSize = oldHeader->Size;

        void* newMemory = Allocate(newSize, alignment, tag);

        if (!newMemory)
            return nullptr;

        std::memcpy(
            newMemory,
            memory,
            std::min(oldSize, newSize)
        );

        Free(memory);

        return newMemory;
    }

}
