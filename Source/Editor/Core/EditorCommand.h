#pragma once

#include <string>
#include <string_view>

namespace SSB::Editor
{
    class EditorCommand
    {
    public:
        virtual ~EditorCommand() = default;

        virtual bool Execute() = 0;
        virtual bool Undo() = 0;

        [[nodiscard]]
        virtual std::string_view GetName() const noexcept = 0;
    };
}
