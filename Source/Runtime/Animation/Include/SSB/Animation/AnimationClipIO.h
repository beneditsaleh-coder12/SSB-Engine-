#pragma once
#include "AnimationAPI.h"
#include "AnimationSystem.h"
#include <filesystem>
#include <string>
namespace SSB::Animation {
class SSB_ANIMATION_API AnimationClipIO {
public:
    static bool Save(const std::filesystem::path& path,const AnimationClip& clip,std::string& error);
    static bool Load(const std::filesystem::path& path,AnimationClip& clip,std::string& error);
};
}
