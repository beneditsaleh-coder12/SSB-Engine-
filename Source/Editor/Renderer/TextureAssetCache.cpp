#include "TextureAssetCache.h"

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <filesystem>
#include <memory>
#include <unordered_map>
#include <utility>

namespace SSB::Editor
{
    namespace
    {
        struct TextureEntry
        {
            std::filesystem::file_time_type Modified{};
            GLuint Id{};
            std::string Error;
        };

        std::unordered_map<std::string, TextureEntry> g_Textures;

        std::string CacheKey(const std::filesystem::path& path)
        {
            std::error_code error;
            const auto absolute = std::filesystem::weakly_canonical(path, error);
            return (error ? path.lexically_normal() : absolute).generic_string();
        }
    }

    GLuint TextureAssetCache::Load(const std::string& path, std::string* error)
    {
        if (error) error->clear();
        if (path.empty()) return 0;

        const std::filesystem::path file(path);
        std::error_code filesystemError;
        if (!std::filesystem::is_regular_file(file, filesystemError) || filesystemError)
        {
            if (error) *error = "Texture file does not exist: " + path;
            return 0;
        }

        const auto modified = std::filesystem::last_write_time(file, filesystemError);
        if (filesystemError)
        {
            if (error) *error = "Cannot read texture timestamp: " + filesystemError.message();
            return 0;
        }

        const std::string key = CacheKey(file);
        auto& entry = g_Textures[key];
        if (entry.Modified == modified)
        {
            if (error) *error = entry.Error;
            return entry.Id;
        }
        if (entry.Id) glDeleteTextures(1, &entry.Id);
        entry = {};
        entry.Modified = modified;

        using SurfacePtr = std::unique_ptr<SDL_Surface, decltype(&SDL_DestroySurface)>;
        SurfacePtr source(IMG_Load(key.c_str()), SDL_DestroySurface);
        if (!source)
        {
            entry.Error = std::string("SDL_image could not load texture: ") + SDL_GetError();
            if (error) *error = entry.Error;
            return 0;
        }
        SurfacePtr rgba(SDL_ConvertSurface(source.get(), SDL_PIXELFORMAT_RGBA32), SDL_DestroySurface);
        if (!rgba)
        {
            entry.Error = std::string("Could not convert texture to RGBA: ") + SDL_GetError();
            if (error) *error = entry.Error;
            return 0;
        }
        if (rgba->w <= 0 || rgba->h <= 0 || !SDL_LockSurface(rgba.get()))
        {
            entry.Error = std::string("Texture surface is invalid or cannot be locked: ") + SDL_GetError();
            if (error) *error = entry.Error;
            return 0;
        }

        GLint previousTexture = 0;
        GLint previousAlignment = 4;
        GLint previousRowLength = 0;
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousTexture);
        glGetIntegerv(GL_UNPACK_ALIGNMENT, &previousAlignment);
        glGetIntegerv(GL_UNPACK_ROW_LENGTH, &previousRowLength);
        for (unsigned int staleErrors = 0; staleErrors < 16 && glGetError() != GL_NO_ERROR; ++staleErrors) {}
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, rgba->pitch / 4);
        glGenTextures(1, &entry.Id);
        glBindTexture(GL_TEXTURE_2D, entry.Id);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, rgba->w, rgba->h, 0,
            GL_RGBA, GL_UNSIGNED_BYTE, rgba->pixels);
        glGenerateMipmap(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(previousTexture));
        glPixelStorei(GL_UNPACK_ALIGNMENT, previousAlignment);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, previousRowLength);
        SDL_UnlockSurface(rgba.get());

        const bool textureCreationFailed = glGetError() != GL_NO_ERROR;
        if (entry.Id == 0 || textureCreationFailed)
        {
            if (entry.Id) glDeleteTextures(1, &entry.Id);
            entry.Id = 0;
            entry.Error = "OpenGL could not create the texture resource.";
        }
        if (error) *error = entry.Error;
        return entry.Id;
    }

    void TextureAssetCache::Clear() noexcept
    {
        for (auto& [key, entry] : g_Textures)
        {
            (void)key;
            if (entry.Id) glDeleteTextures(1, &entry.Id);
        }
        g_Textures.clear();
    }
}
