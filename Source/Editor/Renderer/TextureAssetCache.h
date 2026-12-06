#pragma once

#include <glad/gl.h>

#include <string>

namespace SSB::Editor
{
    // OpenGL textures are created and destroyed on the editor/render thread.
    // Call Clear() before destroying the OpenGL context.
    class TextureAssetCache
    {
    public:
        [[nodiscard]] static GLuint Load(const std::string& path,
            std::string* error = nullptr);
        static void Clear() noexcept;
    };
}
