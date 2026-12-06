#pragma once

#include "EditorScene.h"
#include <filesystem>
#include <string>

namespace SSB::Editor {
class EditorSceneSerializer {
public:
    static bool Save(const EditorScene& scene, const std::filesystem::path& file,
        const std::filesystem::path& projectRoot, std::string& error);
    static bool Load(const std::filesystem::path& file, EditorScene& scene,
        const std::filesystem::path& projectRoot, std::string& error);
};
}
