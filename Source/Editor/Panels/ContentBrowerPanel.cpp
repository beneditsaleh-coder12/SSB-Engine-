#include "../Panels/ContentBrowerPanel.h"

#include "../Core/EditorContext.h"
#include "../Assets/AssimpModelIO.h"
#include "../Scene/EditorScene.h"
#include "../Assets/AssetDragDrop.h"
#include "../Assets/CppScriptAuthoring.h"

#include <SSB/UI/Immediate.h>
#include <SDL3/SDL_dialog.h>

#include <mutex>
#include <system_error>
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

namespace SSB::Editor
{
    namespace
    {
        bool IsSupportedModel(const std::filesystem::path& path)
        {
            std::string extension = path.extension().string();
            std::transform(extension.begin(), extension.end(), extension.begin(),
                [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            return extension == ".fbx" || extension == ".obj" || extension == ".gltf" ||
                extension == ".glb" || extension == ".dae" || extension == ".stl" ||
                extension == ".ply";
        }

        bool IsSupportedTexture(const std::filesystem::path& path)
        {
            std::string extension = path.extension().string();
            std::transform(extension.begin(), extension.end(), extension.begin(),
                [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            return extension == ".png" || extension == ".jpg" || extension == ".jpeg" ||
                extension == ".bmp" || extension == ".tga" || extension == ".webp";
        }

        std::filesystem::path CopyIntoProjectTextures(const std::filesystem::path& source,
            const std::filesystem::path& projectRoot, std::string& error)
        {
            error.clear();
            std::error_code ec;
            if (!std::filesystem::is_regular_file(source, ec) || ec || !IsSupportedTexture(source))
            {
                error = "Choose a readable PNG, JPG, BMP, TGA, or WebP image.";
                return {};
            }
            const auto folder = projectRoot / "Assets" / "Textures";
            std::filesystem::create_directories(folder, ec);
            if (ec) { error = "Cannot create Assets/Textures: " + ec.message(); return {}; }
            const auto absoluteSource = std::filesystem::weakly_canonical(source, ec);
            if (ec) { error = "Cannot resolve texture file: " + ec.message(); return {}; }
            const auto absoluteFolder = std::filesystem::weakly_canonical(folder, ec);
            if (ec) { error = "Cannot resolve texture folder: " + ec.message(); return {}; }
            auto destination = absoluteFolder / source.filename();
            if (absoluteSource == destination) return destination;
            for (unsigned suffix = 1; std::filesystem::exists(destination, ec) && !ec; ++suffix)
                destination = absoluteFolder / (source.stem().string() + "_" +
                    std::to_string(suffix) + source.extension().string());
            if (ec) { error = "Cannot check texture destination: " + ec.message(); return {}; }
            std::filesystem::copy_file(absoluteSource, destination, ec);
            if (ec) { error = "Cannot copy texture into project: " + ec.message(); return {}; }
            return destination;
        }

        std::filesystem::path CopyIntoProjectModels(const std::filesystem::path& source,
            const std::filesystem::path& projectRoot, std::string& error)
        {
            error.clear();
            std::error_code ec;
            if (!std::filesystem::is_regular_file(source, ec) || ec)
            {
                error = "The selected model file cannot be read.";
                return {};
            }
            if (!IsSupportedModel(source))
            {
                error = "Unsupported model format. Use FBX, OBJ, glTF/GLB, DAE, STL, or PLY.";
                return {};
            }

            const auto models = projectRoot / "Assets" / "Models";
            std::filesystem::create_directories(models, ec);
            if (ec)
            {
                error = "Cannot create Assets/Models: " + ec.message();
                return {};
            }

            const auto absoluteSource = std::filesystem::weakly_canonical(source, ec);
            if (ec)
            {
                error = "Cannot resolve model file: " + ec.message();
                return {};
            }
            const auto absoluteModels = std::filesystem::weakly_canonical(models, ec);
            if (ec)
            {
                error = "Cannot resolve project model folder: " + ec.message();
                return {};
            }

            auto destination = absoluteModels / source.filename();
            if (absoluteSource == destination)
                return destination;

            for (unsigned suffix = 1; std::filesystem::exists(destination, ec) && !ec; ++suffix)
                destination = absoluteModels / (source.stem().string() + "_" +
                    std::to_string(suffix) + source.extension().string());
            if (ec)
            {
                error = "Cannot check the destination filename: " + ec.message();
                return {};
            }
            std::filesystem::copy_file(absoluteSource, destination, ec);
            if (ec)
            {
                error = "Cannot copy model into the project: " + ec.message();
                return {};
            }
            return destination;
        }

        bool CreateModelEntity(EditorContext& context, const std::filesystem::path& path)
        {
            std::string importError;
            if (!AssimpModelIO::GetMeshes(path.string(), &importError))
            {
                context.SetStatusMessage("Model import failed: " + importError);
                context.AddLog(EditorLogLevel::Error, "Model import failed: " + importError);
                return false;
            }

            auto& scene = context.GetScene();
            const EntityID id = scene.CreateEntity(path.stem().string());
            if (auto* entity = scene.GetEntity(id))
            {
                entity->ModelAssetPath = path.string();
                entity->PrimitiveType = EditorPrimitiveType::Empty;
                entity->Physics.ColliderEnabled = true;
                entity->Physics.ColliderType = EditorColliderType::Box3D;
                context.GetEntitySelection().Select(scene, id);
                context.SetSelectedPath(entity->Name);
                context.SetStatusMessage("Imported model as a new object: " + path.filename().string());
                return true;
            }
            context.SetStatusMessage("Model was imported, but its scene object could not be created.");
            return false;
        }
    }

    void ContentBrowserPanel::DialogSelected(void* userdata, const char* const* files, int)
    {
        if (!userdata) return;
        std::unique_ptr<std::weak_ptr<DialogResult>> request(
            static_cast<std::weak_ptr<DialogResult>*>(userdata));
        const auto result = request->lock();
        if (!result || !files || !files[0]) return;
        std::lock_guard lock(result->Mutex);
        result->Path = files[0];
    }

    void ContentBrowserPanel::OnSSBUIRender(EditorContext& context)
    {
        if (!m_IsOpen)
            return;

        auto takePath=[](const std::shared_ptr<DialogResult>& result) {
            std::lock_guard lock(result->Mutex);std::string path=std::move(result->Path);result->Path.clear();return path;
        };
        const std::string importPath=takePath(m_ImportResult);
        if (!importPath.empty() && !context.GetProjectRoot().empty()) {
            std::string error;
            const auto destination = CopyIntoProjectModels(importPath, context.GetProjectRoot(), error);
            if (destination.empty()) {
                context.SetStatusMessage("Model import failed: " + error);
                context.AddLog(EditorLogLevel::Error, "Model import failed: " + error);
            } else {
                CreateModelEntity(context, destination);
            }
        }
        const std::string textureImportPath = takePath(m_TextureImportResult);
        if (!textureImportPath.empty() && !context.GetProjectRoot().empty())
        {
            std::string error;
            const auto destination = CopyIntoProjectTextures(textureImportPath, context.GetProjectRoot(), error);
            if (destination.empty())
            {
                context.SetStatusMessage("Texture import failed: " + error);
                context.AddLog(EditorLogLevel::Error, "Texture import failed: " + error);
            }
            else
            {
                context.SetSelectedPath(destination);
                context.SetStatusMessage("Imported texture: " + destination.filename().string());
            }
        }
        const std::string exportPath=takePath(m_ExportResult);
        if(!exportPath.empty()&&!m_ExportSource.empty()) {
            std::string exportError;if(AssimpModelIO::ExportModel(m_ExportSource,exportPath,exportError))context.SetStatusMessage("Exported model: "+exportPath);
            else context.SetStatusMessage("Model export failed: "+exportError);
            m_ExportSource.clear();
        }

        if (SSB::UI::Immediate::Begin("Content Browser", &m_IsOpen))

        {
            const auto& projectRoot = context.GetProjectRoot();
            if (!projectRoot.empty() && m_CurrentProjectRoot != projectRoot) {
                m_CurrentProjectRoot = projectRoot;
                m_CurrentDirectory = projectRoot;
            }

            if (projectRoot.empty())
            {
                SSB::UI::Immediate::TextDisabled("No project is currently open.");
            }
            else
            {
                static char scriptName[64] = "NewScript";
                SSB::UI::Immediate::InputText("C++ Script Name", scriptName, sizeof(scriptName));
                if (SSB::UI::Immediate::Button("Create C++ Script in Visual Studio"))
                {
                    std::filesystem::path scriptFile;
                    std::string className, error;
                    if (CreateCppScript(projectRoot, scriptName, scriptFile, className, error))
                    {
                        const bool opened = OpenInVisualStudio(scriptFile);
                        context.SetSelectedPath(scriptFile);
                        context.SetStatusMessage(opened
                            ? "Created and opened C++ script: " + className
                            : "Created C++ script; Visual Studio could not be launched automatically.");
                    }
                    else
                    {
                        context.SetStatusMessage("C++ script creation failed: " + error);
                        context.AddLog(EditorLogLevel::Error, "C++ script creation failed: " + error);
                    }
                }
                SSB::UI::Immediate::TextDisabled("Scripts use the Runtime NativeScript lifecycle; see Docs/CPP_SCRIPTS.md.");
                SSB::UI::Immediate::Separator();

                static const SDL_DialogFileFilter importFilter[]={
                    {"3D models","*.fbx;*.obj;*.gltf;*.glb;*.dae;*.stl;*.ply"},
                    {"All files","*"}
                };
                if(SSB::UI::Immediate::Button("Import 3D Model"))
                    SDL_ShowOpenFileDialog(DialogSelected,new std::weak_ptr<DialogResult>(m_ImportResult),SDL_GetKeyboardFocus(),importFilter,2,
                        (projectRoot/"Assets"/"Models").string().c_str(),false);
                static const SDL_DialogFileFilter textureFilters[]={
                    {"Textures","*.png;*.jpg;*.jpeg;*.bmp;*.tga;*.webp"},
                    {"All files","*"}
                };
                SSB::UI::Immediate::SameLine();
                if (SSB::UI::Immediate::Button("Import Texture"))
                    SDL_ShowOpenFileDialog(DialogSelected, new std::weak_ptr<DialogResult>(m_TextureImportResult), SDL_GetKeyboardFocus(),
                        textureFilters, 2, (projectRoot/"Assets"/"Textures").string().c_str(), false);
                SSB::UI::Immediate::SameLine();
                const EditorEntity* selected=context.GetScene().GetEntity(context.GetEntitySelection().GetSelectedEntity());
                if(!selected||selected->ModelAssetPath.empty())SSB::UI::Immediate::BeginDisabled();
                if(SSB::UI::Immediate::Button("Export Selected Model")&&selected&&!selected->ModelAssetPath.empty()) {
                    m_ExportSource=selected->ModelAssetPath;
                    static const SDL_DialogFileFilter exportFilters[]={
                        {"glTF binary","*.glb"},{"glTF","*.gltf"},{"Wavefront OBJ","*.obj"},
                        {"FBX","*.fbx"},{"STL","*.stl"},{"PLY","*.ply"}
                    };
                    SDL_ShowSaveFileDialog(DialogSelected,new std::weak_ptr<DialogResult>(m_ExportResult),SDL_GetKeyboardFocus(),exportFilters,6,
                        std::filesystem::path(selected->ModelAssetPath).parent_path().string().c_str());
                }
                if(!selected||selected->ModelAssetPath.empty())SSB::UI::Immediate::EndDisabled();
                const auto selectedAsset = context.GetSelectedPath();
                std::error_code selectedAssetError;
                const bool selectedModel = !selectedAsset.empty() && IsSupportedModel(selectedAsset) &&
                    std::filesystem::is_regular_file(selectedAsset, selectedAssetError) && !selectedAssetError;
                SSB::UI::Immediate::SameLine();
                if (!selectedModel) SSB::UI::Immediate::BeginDisabled();
                if (SSB::UI::Immediate::Button("Create Object From Selected Asset") && selectedModel)
                    CreateModelEntity(context, selectedAsset);
                if (!selectedModel) SSB::UI::Immediate::EndDisabled();
                SSB::UI::Immediate::Separator();
                if (m_CurrentDirectory.empty())
                    m_CurrentDirectory = projectRoot;

                    std::error_code rootError, currentError;
                    const auto canonicalRoot = std::filesystem::weakly_canonical(projectRoot, rootError);
                    const auto canonicalCurrent = std::filesystem::weakly_canonical(m_CurrentDirectory, currentError);
                    const bool atProjectRoot = !rootError && !currentError && canonicalCurrent == canonicalRoot;
                    SSB::UI::Immediate::BeginDisabled(atProjectRoot);
                    if (SSB::UI::Immediate::Button("Back"))
                {
                        if (!atProjectRoot && m_CurrentDirectory.has_parent_path())
                    {
                        m_CurrentDirectory =
                            m_CurrentDirectory.parent_path();
                    }
                }
                    SSB::UI::Immediate::EndDisabled();

                SSB::UI::Immediate::SameLine();

                SSB::UI::Immediate::Text(
                    "%s",
                    m_CurrentDirectory.string().c_str()
                );

                SSB::UI::Immediate::Separator();

                std::error_code error;

                std::filesystem::directory_iterator iterator(

                    m_CurrentDirectory,
                    error
                );

                if (error)
                {
                    SSB::UI::Immediate::Text(
                        "Directory error: %s",
                        error.message().c_str()
                    );
                }
                else
                {
                    for (const auto& entry : iterator)
                    {
                        const std::string name =
                            entry.path().filename().string();

                        const bool isDirectory =
                            entry.is_directory(error);


                        if (error)
                        {
                            error.clear();
                            continue;
                        }

                        const std::string label =
                            isDirectory ? "[DIR] " + name : name;

                        SSB::UI::Immediate::PushID(entry.path().string().c_str());
                        if (SSB::UI::Immediate::Selectable(label.c_str()))
                        {
                            if (isDirectory)
                            {
                                m_CurrentDirectory = entry.path();
                            }
                            else
                            {

                                context.SetSelectedPath(entry.path());

                                context.SetStatusMessage(
                                    "Selected asset: " + name
                                );
                            }
                        }
                        if (!isDirectory)
                            AssetDragDrop::BeginDrag(entry.path());
                        if (!isDirectory && IsSupportedModel(entry.path())) {
                            SSB::UI::Immediate::SameLine();
                            if (SSB::UI::Immediate::SmallButton("Create Object"))
                                CreateModelEntity(context, entry.path());
                        }
                        SSB::UI::Immediate::PopID();
                    }
                }
            }
        }

        SSB::UI::Immediate::End();
    }
}
