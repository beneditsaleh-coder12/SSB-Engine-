#include "ScriptsPanel.h"

#include "../Assets/CppScriptAuthoring.h"
#include "../Core/EditorContext.h"
#include "../Scene/EditorScene.h"
#include "../Scene/EnttitySelection.h"

#include <SSB/UI/Immediate.h>

#include <algorithm>
#include <array>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

namespace SSB::Editor {
namespace {

bool IsCppSource(const std::filesystem::path& path)
{
    const auto extension = path.extension().string();
    return extension == ".cpp" || extension == ".cc" || extension == ".cxx" ||
        extension == ".h" || extension == ".hpp" || extension == ".hh";
}

std::vector<std::filesystem::path> CollectScripts(const std::filesystem::path& root)
{
    std::vector<std::filesystem::path> scripts;
    std::error_code error;
    if (!std::filesystem::is_directory(root, error) || error)
        return scripts;
    const auto options = std::filesystem::directory_options::skip_permission_denied;
    for (std::filesystem::recursive_directory_iterator it(root, options, error), end;
        !error && it != end; it.increment(error)) {
        if (it->is_symlink(error)) {
            if (it->is_directory(error)) it.disable_recursion_pending();
            error.clear();
            continue;
        }
        if (it->is_regular_file(error) && !error && IsCppSource(it->path()))
            scripts.push_back(it->path());
        error.clear();
        if (scripts.size() >= 4000) break;
    }
    std::sort(scripts.begin(), scripts.end());
    return scripts;
}

}

void ScriptsPanel::OnSSBUIRender(EditorContext& context)
{
    using namespace SSB::UI::Immediate;
    if (!Begin("Scripts", &m_IsOpen)) { End(); return; }
    const auto projectRoot = context.GetProjectRoot();
    if (projectRoot.empty()) {
        TextDisabled("Ouvrez un projet pour parcourir ses scripts C++.");
        End();
        return;
    }

    static char newScriptName[64] = "NewScript";
    InputText("Nom du script C++", newScriptName, sizeof(newScriptName));
    if (Button("Créer et ouvrir dans Visual Studio")) {
        std::filesystem::path sourceFile;
        std::string className, error;
        if (CreateCppScript(projectRoot, newScriptName, sourceFile, className, error)) {
            context.SetSelectedPath(sourceFile);
            const bool opened = OpenInVisualStudio(sourceFile);
            context.SetStatusMessage(opened
                ? "Script créé et ouvert : " + className
                : "Script créé : " + sourceFile.string());
        } else {
            context.SetStatusMessage("Création du script impossible : " + error);
            context.AddLog(EditorLogLevel::Error, "Échec de création du script C++ : " + error);
        }
    }
    TextDisabled("Les scripts natifs sont compilés dans l'application hôte du runtime. Consultez Docs/CPP_SCRIPTS.md.");
    Separator();

    const auto scripts = CollectScripts(projectRoot / "Source");
    Text("Scripts C++ du projet : %zu", scripts.size());
    const EntityID selectedID = context.GetEntitySelection().GetSelectedEntity();
    EditorEntity* selected = context.GetScene().GetEntity(selectedID);
    if (selected)
        TextDisabled("Objet sélectionné : %s", selected->Name.c_str());
    if (scripts.empty()) {
        TextDisabled("Aucun fichier C++ trouvé dans le dossier Source.");
        End();
        return;
    }

    for (const auto& path : scripts) {
        const std::string relative = std::filesystem::relative(path, projectRoot).generic_string();
        PushID(path.string().c_str());
        TextUnformatted(relative.c_str());
        SameLine();
        if (SmallButton("Ouvrir")) {
            context.SetSelectedPath(path);
            if (!OpenInVisualStudio(path))
                context.SetStatusMessage("Impossible de lancer Visual Studio pour : " + path.filename().string());
            else
                context.SetStatusMessage("Script ouvert dans Visual Studio : " + path.filename().string());
        }
        if (selected && path.extension() != ".h" && path.extension() != ".hpp" &&
            path.extension() != ".hh") {
            SameLine();
            if (SmallButton("Associer à l'objet")) {
                selected->ScriptClassName = path.stem().string();
                context.SetStatusMessage("Classe native associée : " + selected->ScriptClassName);
            }
        }
        PopID();
    }
    End();
}

}
