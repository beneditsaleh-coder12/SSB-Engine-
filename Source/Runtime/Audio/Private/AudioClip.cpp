#include "SSB/Audio/AudioClip.h"

#include <utility>

namespace SSB
{
    AudioClip::~AudioClip()
    {
        Unload();
    }

    AudioClip::AudioClip(AudioClip&& other) noexcept
        : m_spec{ other.m_spec },
        m_buffer{ std::exchange(other.m_buffer, nullptr) },
        m_length{

std::exchange(other.m_length, 0) }
    {
        other.m_spec = {};
    }

    AudioClip& AudioClip::operator=(AudioClip&& other) noexcept
    {
        if (this != &other)
        {
            Unload();

            m_spec = other.m_spec;
            m_buffer = std::exchange(other.m_buffer, nullptr);
            m_length = std::exchange(other.m_length, 0);

            other.m_spec = {};
        }


        return *this;
    }

    bool AudioClip::Load(const std::string& filepath)
    {
        Unload();

        if (!SDL_LoadWAV(filepath.c_str(), &m_spec, &m_buffer, &m_length))
            return false;

        return true;
    }

    void AudioClip::Unload() noexcept
    {
        if (m_buffer)
        {
            SDL_free(m_buffer);

            m_buffer = nullptr;
        }

        m_length = 0;
        m_spec = {};
    }

    bool AudioClip::IsLoaded() const noexcept
    {
        return m_buffer != nullptr && m_length > 0;
    }

    const SDL_AudioSpec& AudioClip::GetSpec() const noexcept
    {
        return m_spec;
    }

    const Uint8* AudioClip::GetBuffer()

        const noexcept
    {
        return m_buffer;
    }

    Uint32 AudioClip::GetLength() const noexcept
    {
        return m_length;
    }
}
