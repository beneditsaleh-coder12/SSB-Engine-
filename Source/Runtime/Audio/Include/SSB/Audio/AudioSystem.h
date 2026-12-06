#pragma once

#include "AudioAPI.h"
#include "AudioClip.h"

#include <SDL3/SDL.h>


namespace SSB
{
    class SSB_AUDIO_API AudioSystem
    {
    public:
        AudioSystem() = default;
        ~AudioSystem();

        AudioSystem(const AudioSystem&) = delete;
        AudioSystem& operator=(const AudioSystem&) = delete;

        bool Initialize(const AudioClip& referenceClip);
        void Shutdown() noexcept;

        bool Play(const AudioClip& clip);
        void Pause() noexcept;
        void Resume() noexcept;

        void Clear() noexcept;

        bool IsInitialized() const noexcept;
        bool IsPaused() const noexcept;

        void SetVolume(float volume) noexcept;
        float GetVolume() const noexcept;

    private:
        SDL_AudioStream* m_stream{ nullptr };
        SDL_AudioSpec m_spec{};

        float m_volume{ 1.0f };
        bool m_paused{ true };
    };
}
