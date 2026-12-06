#include "EditorStringUtils.h"

#include <algorithm>
#include <cctype>

namespace SSB::Editor::EditorStringUtils
{
    std::string Trim(std::string_view value)
    {
        const auto first = value.find_first_not_of(" \t\n\r");

        if (first == std::string_view::npos)
            return {};

        const auto last = value.find_last_not_of(" \t\n\r");

        return std::string(value.substr(first, last - first + 1));
    }

    std::string ToLower(std::string_view value)
    {
        std::string result(value);


        std::transform(
            result.begin(),
            result.end(),
            result.begin(),
            [](unsigned char character)
            {
                return static_cast<char>(std::tolower(character));
            }
        );

        return result;
    }

    std::string ToUpper(std::string_view value)
    {
        std::string result(value);

        std::transform(

            result.begin(),
            result.end(),
            result.begin(),
            [](unsigned char character)
            {
                return static_cast<char>(std::toupper(character));
            }
        );

        return result;
    }

    bool Contains(std::string_view text, std::string_view search)
    {
        return text.find(search) != std::string_view::npos;
    }

    bool StartsWith(std::string_view text,

        std::string_view prefix)
    {
        return text.starts_with(prefix);
    }

    bool EndsWith(std::string_view text, std::string_view suffix)
    {
        return text.ends_with(suffix);
    }
}
