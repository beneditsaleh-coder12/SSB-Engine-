#pragma once

#include <filesystem>
#include <string>

namespace SSB::Editor
{
    bool CreateCppScript(const std::filesystem::path& projectRoot,
        const std::string& requestedName, std::filesystem::path& sourceFile,
        std::string& className, std::string& error);
    bool OpenInVisualStudio(const std::filesystem::path& sourceFile);
}
