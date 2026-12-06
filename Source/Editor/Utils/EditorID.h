#pragma once

#include <cstdint>

namespace SSB::Editor
{
    class EditorID
    {
    public:
        using Value = std::uint64_t;

        [[nodiscard]]
        static Value Generate() noexcept;

    private:
        static Value s_NextID;
    };

}
