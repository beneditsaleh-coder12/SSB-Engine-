#pragma once

#include <string>
#include <string_view>

namespace SSB::Editor::EditorStringUtils
{
    [[nodiscard]]
    std::string Trim(std::string_view value);

    [[nodiscard]]
    std::string ToLower(std::string_view value);

    [[nodiscard]]
    std::string ToUpper(std::string_view value);

    [[nodiscard]]
    bool Contains(
        std::string_view text,
        std::string_view search
    );

    [[nodiscard]]
    bool StartsWith(
        std::string_view text,
        std::string_view prefix
    );

    [[nodiscard]]
    bool EndsWith(
        std::string_view text,
        std::string_view suffix
    );

}
