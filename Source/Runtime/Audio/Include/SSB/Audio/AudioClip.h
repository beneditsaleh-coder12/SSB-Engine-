#pragma once

#include "AudioAPI.h"

#include <SDL3/SDL.h>

#include <string>

namespace SSB
{
    class SSB_AUDIO_API AudioClip
    {
    public:
        AudioClip() = default;
        ~AudioClip();

        AudioClip(const AudioClip&) = delete;
        AudioClip& operator=(const AudioClip&) = delete;


        AudioClip(AudioClip&& other) noexcept;
        AudioClip& operator=(AudioClip&& other) noexcept;

        bool Load(const std::string& filepath);
        void Unload() noexcept;

        bool IsLoaded() const noexcept;

        const SDL_AudioSpec& GetSpec() const noexcept;
        const Uint8* GetBuffer() const noexcept;
        Uint32 GetLength() const noexcept;

    private:
        SDL_AudioSpec m_spec{};
        Uint8* m_buffer{ nullptr };
        Uint32 m_length{ 0 };

    };
}
