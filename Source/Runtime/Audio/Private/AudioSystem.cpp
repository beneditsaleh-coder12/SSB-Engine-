#include "SSB/Audio/AudioSystem.h"

#include <algorithm>

namespace SSB
{
    AudioSystem::~AudioSystem()
    {
        Shutdown();
    }

    bool AudioSystem::Initialize(const AudioClip& referenceClip)
    {
        Shutdown();

        if (!referenceClip.IsLoaded())
            return false;

        m_spec = referenceClip.GetSpec();

        m_stream = SDL_OpenAudioDeviceStream(
            SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
            &m_spec,
            nullptr,
            nullptr
        );

        if (!m_stream)
        {
            m_spec = {};
            return false;
        }

        m_paused = true;
        m_volume = 1.0f;

        return true;

    }

    void AudioSystem::Shutdown() noexcept
    {
        if (m_stream)
        {
            SDL_DestroyAudioStream(m_stream);
            m_stream = nullptr;
        }

        m_spec = {};
        m_paused = true;
        m_volume = 1.0f;
    }

    bool AudioSystem::Play(const AudioClip& clip)
    {
        if (!m_stream || !clip.IsLoaded())
            return false;


        const SDL_AudioSpec& clipSpec = clip.GetSpec();

        if (clipSpec.format != m_spec.format ||
            clipSpec.channels != m_spec.channels ||
            clipSpec.freq != m_spec.freq)
        {
            return false;
        }

        if (!SDL_PutAudioStreamData(
            m_stream,
            clip.GetBuffer(),
            static_cast<int>(clip.GetLength())))
        {
            return false;
        }

        if (m_paused)

            Resume();

        return true;
    }

    void AudioSystem::Pause() noexcept
    {
        if (m_stream && !m_paused)
        {
            SDL_PauseAudioStreamDevice(m_stream);
            m_paused = true;
        }
    }

    void AudioSystem::Resume() noexcept
    {
        if (m_stream && m_paused)
        {
            SDL_ResumeAudioStreamDevice(m_stream);
            m_paused = false;
        }
    }

    void AudioSystem::Clear() noexcept
    {
        if (m_stream)
            SDL_ClearAudioStream(m_stream);
    }

    bool AudioSystem::IsInitialized() const noexcept
    {
        return m_stream != nullptr;
    }

    bool AudioSystem::IsPaused() const noexcept
    {
        return m_paused;

    }

    void AudioSystem::SetVolume(float volume) noexcept
    {
        m_volume = std::clamp(volume, 0.0f, 1.0f);

        if (m_stream)
            SDL_SetAudioStreamGain(m_stream, m_volume);
    }

    float AudioSystem::GetVolume() const noexcept
    {
        return m_volume;
    }
}
