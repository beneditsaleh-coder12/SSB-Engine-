#pragma once

#include "AnimationAPI.h"
#include "../../../../Math/Include/SSB/Math/Vector3.h"
#include "../../../../Scene/Include/SSB/Scene/Scene.h"

#include <cstddef>
#include <unordered_map>
#include <vector>
#include <string>

namespace SSB::Animation
{
    struct TransformKeyframe { float Time{}; SSB::Vector3 Position{}; SSB::Vector3 RotationDegrees{}; SSB::Vector3 Scale{1.0f}; };
    struct AnimationClip { std::string Name{"New Clip"}; std::vector<TransformKeyframe> Keys{}; bool Loop{true}; bool Playing{true}; float PlaybackSpeed{1.0f}; };
    struct MotionSettings
    {
        SSB::Vector3 RotationDegreesPerSecond{ 0.0f, 45.0f, 0.0f };
        SSB::Vector3 PositionAmplitude{};
        SSB::Vector3 ScaleAmplitude{};
        float FrequencyHz{ 1.0f };
        float PlaybackSpeed{ 1.0f };
        bool Paused{ false };
    };

    class SSB_ANIMATION_API AnimationSystem
    {
    public:
        void SetSpin(SSB::EntityID entityID, bool enabled,
            const SSB::Vector3& degreesPerSecond);
        void SetMotion(SSB::EntityID entityID, bool enabled,
            const MotionSettings& settings, const SSB::Transform& transform);
        void SetClip(SSB::EntityID entityID, const AnimationClip& clip);
        void CrossFadeClip(SSB::EntityID entityID,const AnimationClip& clip,
            const SSB::Transform& from,float fadeSeconds);
        void PlayClip(SSB::EntityID entityID, bool restart = false) noexcept;
        void StopClip(SSB::EntityID entityID) noexcept;
        void Clear() noexcept;
        void Update(float deltaTime, SSB::Scene& scene);
        [[nodiscard]] std::size_t GetAnimatedEntityCount() const noexcept;
        [[nodiscard]] std::size_t GetClipCount() const noexcept { return m_clips.size(); }

    private:
        struct Track { MotionSettings Settings{}; SSB::Vector3 BasePosition{};
            SSB::Vector3 BaseScale{1.0f}; float Phase{}; };
        std::unordered_map<SSB::EntityID, Track> m_tracks{};
        struct ClipTrack { AnimationClip Clip{}; float Time{}; SSB::Transform FadeFrom{}; float FadeTime{}; float FadeDuration{}; };
        std::unordered_map<SSB::EntityID, ClipTrack> m_clips{};
    };
}
