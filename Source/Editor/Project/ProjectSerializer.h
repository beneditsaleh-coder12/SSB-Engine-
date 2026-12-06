#pragma once

#include "EditorProject.h"

#include <filesystem>
#include <string>

namespace SSB::Editor
{
    class ProjectSerializer
    {
    public:
        static bool Serialize(
            const EditorProject& project,
            std::string& errorMessage
        );

        static bool Deserialize(
            const std::filesystem::path& projectFile,
            EditorProject& outputProject,
            std::string& errorMessage
        );

    };
}








