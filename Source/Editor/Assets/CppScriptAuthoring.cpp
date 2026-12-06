#include "CppScriptAuthoring.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <string_view>

#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#endif

namespace SSB::Editor
{
    namespace
    {
        std::string MakeIdentifier(std::string value)
        {
            for (char& character : value)
            {
                const auto c = static_cast<unsigned char>(character);
                if (!std::isalnum(c) && character != '_') character = '_';
            }
            if (value.empty()) value = "NewScript";
            if (std::isdigit(static_cast<unsigned char>(value.front()))) value.insert(value.begin(), '_');
            return value;
        }

#ifdef _WIN32
        std::wstring FindVisualStudio()
        {
            constexpr const wchar_t* versions[] = { L"18.0", L"17.0", L"16.0", L"15.0" };
            constexpr const wchar_t* registryPaths[] = {
                L"SOFTWARE\\Microsoft\\VisualStudio\\SxS\\VS7",
                L"SOFTWARE\\WOW6432Node\\Microsoft\\VisualStudio\\SxS\\VS7"
            };
            for (const wchar_t* registryPath : registryPaths)
            {
                HKEY key{};
                if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, registryPath, 0, KEY_READ, &key) != ERROR_SUCCESS)
                    continue;
                for (const wchar_t* version : versions)
                {
                    wchar_t installPath[1024]{};
                    DWORD bytes = sizeof(installPath);
                    if (RegQueryValueExW(key, version, nullptr, nullptr,
                        reinterpret_cast<BYTE*>(installPath), &bytes) != ERROR_SUCCESS)
                        continue;
                    std::wstring executable = installPath;
                    executable += L"Common7\\IDE\\devenv.exe";
                    if (GetFileAttributesW(executable.c_str()) != INVALID_FILE_ATTRIBUTES)
                    {
                        RegCloseKey(key);
                        return executable;
                    }
                }
                RegCloseKey(key);
            }
            return {};
        }
#endif
    }

    bool CreateCppScript(const std::filesystem::path& projectRoot,
        const std::string& requestedName, std::filesystem::path& sourceFile,
        std::string& className, std::string& error)
    {
        error.clear();
        sourceFile.clear();
        className = MakeIdentifier(requestedName);
        if (projectRoot.empty()) { error = "No active project."; return false; }
        const auto directory = projectRoot / "Source" / "Scripts";
        std::error_code filesystemError;
        std::filesystem::create_directories(directory, filesystemError);
        if (filesystemError) { error = "Cannot create Source/Scripts: " + filesystemError.message(); return false; }

        const auto headerPath = directory / (className + ".h");
        sourceFile = directory / (className + ".cpp");
        if (std::filesystem::exists(headerPath, filesystemError) ||
            std::filesystem::exists(sourceFile, filesystemError))
        {
            error = "A script with that name already exists.";
            return false;
        }

        std::ofstream header(headerPath, std::ios::binary);
        std::ofstream source(sourceFile, std::ios::binary);
        if (!header || !source) { error = "Cannot create the C++ script files."; return false; }
        header << "#pragma once\n\n"
               << "#include <SSB/Scripting/NativeScript.h>\n"
               << "#include <SSB/Scripting/ScriptSystem.h>\n\n"
               << "class " << className << " final : public SSB::Scripting::NativeScript\n{\npublic:\n"
               << "    void OnCreate(Engine& engine, SSB::SceneEntity& self) override;\n"
               << "    void OnUpdate(Engine& engine, SSB::SceneEntity& self, float deltaSeconds) override;\n"
               << "    void OnDestroy(Engine& engine, SSB::SceneEntity& self) override;\n};\n\n"
               << "inline void Register" << className << "(SSB::Scripting::ScriptSystem& scripts)\n{\n"
               << "    scripts.Register<" << className << ">(\"" << className << "\");\n}\n";
        source << "#include \"" << className << ".h\"\n"
               << "#include <SSB/Engine/Engine.h>\n\n"
               << "void " << className << "::OnCreate(Engine& engine, SSB::SceneEntity& self)\n{\n"
               << "    (void)engine; (void)self;\n}\n\n"
               << "void " << className << "::OnUpdate(Engine& engine, SSB::SceneEntity& self, float deltaSeconds)\n{\n"
               << "    (void)engine; (void)self; (void)deltaSeconds;\n}\n\n"
               << "void " << className << "::OnDestroy(Engine& engine, SSB::SceneEntity& self)\n{\n"
               << "    (void)engine; (void)self;\n}\n";
        header.flush();
        source.flush();
        if (!header || !source) { error = "Failed while writing the script files."; return false; }
        return true;
    }

    bool OpenInVisualStudio(const std::filesystem::path& sourceFile)
    {
#ifdef _WIN32
        const std::wstring executable = FindVisualStudio();
        if (!executable.empty())
        {
            const std::wstring arguments = L"\"" + sourceFile.wstring() + L"\"";
            const auto result = reinterpret_cast<std::intptr_t>(ShellExecuteW(nullptr, L"open",
                executable.c_str(), arguments.c_str(), nullptr, SW_SHOWNORMAL));
            return result > 32;
        }
        const auto result = reinterpret_cast<std::intptr_t>(ShellExecuteW(nullptr, L"open",
            sourceFile.c_str(), nullptr, sourceFile.parent_path().c_str(), SW_SHOWNORMAL));
        return result > 32;
#else
        (void)sourceFile;
        return false;
#endif
    }
}
