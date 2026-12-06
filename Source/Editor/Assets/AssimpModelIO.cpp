#include "AssimpModelIO.h"

#include <assimp/Exporter.hpp>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <mutex>
#include <unordered_map>
#include <utility>

namespace SSB::Editor::AssimpModelIO {
namespace {
struct CacheEntry { std::filesystem::file_time_type Modified{}; std::vector<Mesh> Meshes; };
std::unordered_map<std::string, CacheEntry> g_cache;
std::mutex g_mutex;
unsigned int ImportFlags() {
    return aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_JoinIdenticalVertices |
        aiProcess_ImproveCacheLocality | aiProcess_PreTransformVertices | aiProcess_ValidateDataStructure;
}
std::string ExportFormat(const std::filesystem::path& p) {
    std::string ext=p.extension().string();std::transform(ext.begin(),ext.end(),ext.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});
    if(ext==".obj")return "obj";if(ext==".fbx")return "fbx";if(ext==".glb")return "glb2";
    if(ext==".gltf")return "gltf2";if(ext==".dae")return "collada";if(ext==".stl")return "stl";if(ext==".ply")return "ply";return {};
}
}

const std::vector<Mesh>* GetMeshes(const std::string& path,std::string* error) {
    if(path.empty()){if(error)*error="No model path was provided.";return nullptr;}
    std::error_code ec;const auto stamp=std::filesystem::last_write_time(path,ec);
    if(ec){if(error)*error="Model file cannot be read: "+path;return nullptr;}
    std::lock_guard lock(g_mutex);auto& cached=g_cache[path];if(cached.Modified==stamp&&!cached.Meshes.empty())return &cached.Meshes;
    Assimp::Importer importer;const aiScene* scene=importer.ReadFile(path,ImportFlags());
    if(!scene||!scene->HasMeshes()){cached.Meshes.clear();if(error)*error=importer.GetErrorString();return nullptr;}
    std::vector<Mesh> loaded;loaded.reserve(scene->mNumMeshes);
    for(unsigned int meshIndex=0;meshIndex<scene->mNumMeshes;++meshIndex){const aiMesh* source=scene->mMeshes[meshIndex];if(!source||!source->HasPositions())continue;Mesh mesh;mesh.Vertices.resize(source->mNumVertices);
        for(unsigned int i=0;i<source->mNumVertices;++i){auto& v=mesh.Vertices[i];const auto& p=source->mVertices[i];v.Position[0]=p.x;v.Position[1]=p.y;v.Position[2]=p.z;
        if(source->HasNormals()){const auto& n=source->mNormals[i];v.Normal[0]=n.x;v.Normal[1]=n.y;v.Normal[2]=n.z;}
            if(source->HasTextureCoords(0)){const auto& uv=source->mTextureCoords[0][i];v.UV[0]=uv.x;v.UV[1]=uv.y;}
            if(source->HasVertexColors(0)){const auto& c=source->mColors[0][i];v.Color[0]=c.r;v.Color[1]=c.g;v.Color[2]=c.b;v.Color[3]=c.a;}}
        for(unsigned int f=0;f<source->mNumFaces;++f){const aiFace& face=source->mFaces[f];for(unsigned int k=0;k<face.mNumIndices;++k)mesh.Indices.push_back(face.mIndices[k]);}
        if(mesh.IsValid())loaded.push_back(std::move(mesh));}
    if(loaded.empty()){cached.Meshes.clear();if(error)*error="The imported file has no triangle meshes.";return nullptr;}
    cached.Modified=stamp;cached.Meshes=std::move(loaded);return &cached.Meshes;
}

bool ExportModel(const std::string& sourcePath,const std::string& outputPath,std::string& error) {
    error.clear();const std::string format=ExportFormat(outputPath);if(format.empty()){error="Unsupported export format. Use OBJ, FBX, glTF/GLB, DAE, STL, or PLY.";return false;}
    Assimp::Importer importer;const aiScene* scene=importer.ReadFile(sourcePath,ImportFlags());if(!scene||!scene->HasMeshes()){error=importer.GetErrorString();return false;}
    Assimp::Exporter exporter;const aiReturn result=exporter.Export(scene,format,outputPath);
    if(result!=aiReturn_SUCCESS){error=exporter.GetErrorString();return false;}return true;
}
}
