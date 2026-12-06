#pragma once

#include "../Renderer/Mesh.h"
#include <string>
#include <vector>

namespace SSB::Editor::AssimpModelIO {
    const std::vector<Mesh>* GetMeshes(const std::string& path, std::string* error = nullptr);
    bool ExportModel(const std::string& sourcePath, const std::string& outputPath, std::string& error);
}
