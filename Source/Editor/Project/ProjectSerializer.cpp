#include "ProjectSerializer.h"

#include <fstream>

#include <iomanip>
#include <string>

namespace SSB::Editor
{
    bool ProjectSerializer::Serialize(
        const EditorProject& project,
        std::string& errorMessage
    )
    {
        errorMessage.clear();

        if (!project.IsValid())
        {
            errorMessage = "Invalid project data.";
            return false;
        }

        std::error_code error;

        if (!std::filesystem::is_directory(
            project.GetRootDirectory(), error))
        {
            errorMessage = "Project directory does not exist.";
            return false;
        }

        std::ofstream file(
            project.GetProjectFilePath(),
            std::ios::out | std::ios::trunc
        );

        if (!file.is_open())
        {
            errorMessage = "Unable to open project file for writing.";
            return false;
        }

        file << "SSB_PROJECT\n";

        file << "Version "
            << EditorProject::GetFormatVersion() << '\n';

        file << "Name "
            << std::quoted(project.GetName()) << '\n';

        file << "StartupScene "
            << std::quoted(
                project.GetStartupScene().generic_string()
            )
            << '\n';

        file.flush();

        if (!file.good())
        {
            errorMessage = "Failed while writing project data.";

            return false;
        }

        return true;
    }

    bool ProjectSerializer::Deserialize(
        const std::filesystem::path& projectFile,
        EditorProject& outputProject,
        std::string& errorMessage
    )
    {
        errorMessage.clear();

        std::ifstream file(projectFile);

        if (!file.is_open())
        {
            errorMessage = "Unable to open project file.";

            return false;
        }

        std::string signature;

        if (!std::getline(file, signature)
            || signature != "SSB_PROJECT")
        {
            errorMessage = "Invalid SSB project file.";
            return false;
        }

        unsigned int version = 0;
        std::string name;
        std::string startupScene;

        std::string key;

        if (!(file >> key >> version) || key != "Version")

        {
            errorMessage = "Missing project format version.";
            return false;
        }

        if (version != EditorProject::GetFormatVersion())
        {
            errorMessage = "Unsupported project format version.";
            return false;
        }

        if (!(file >> key >> std::quoted(name))
            || key != "Name")
        {
            errorMessage = "Missing project name.";
            return false;
        }


        if (!(file >> key >> std::quoted(startupScene))
            || key != "StartupScene")
        {
            errorMessage = "Missing startup scene information.";
            return false;
        }

        if (name.empty())
        {
            errorMessage = "Project name cannot be empty.";
            return false;
        }

        const std::filesystem::path rootDirectory =
            projectFile.parent_path();

        outputProject = EditorProject(name, rootDirectory);
        outputProject.SetProjectFilePath(projectFile);
        outputProject.SetStartupScene(startupScene);

        if (!outputProject.IsValid())
        {
            errorMessage = "Loaded project data is invalid.";
            return false;
        }

        return true;
    }
}
