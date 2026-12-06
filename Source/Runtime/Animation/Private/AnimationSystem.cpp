#include <SSB/Animation/AnimationSystem.h>
#include <SSB/Math/Quaternion.h>

#include <cmath>
#include <algorithm>

namespace SSB::Animation
{
    void AnimationSystem::SetSpin(
        SSB::EntityID entityID,
        bool enabled,
        const SSB::Vector3& degreesPerSecond)
    {
        MotionSettings settings{};
        settings.RotationDegreesPerSecond = degreesPerSecond;
        auto found = m_tracks.find(entityID);
        SSB::Transform transform{};
        if (found != m_tracks.end())
        {
            transform.Position = found->second.BasePosition;
            transform.Scale = found->second.BaseScale;
        }
        SetMotion(entityID, enabled, settings, transform);
    }

    void AnimationSystem::SetMotion(SSB::EntityID entityID, bool enabled,
        const MotionSettings& settings, const SSB::Transform& transform)
    {
        if (entityID == 0 || !enabled) { m_tracks.erase(entityID); return; }
        auto [it, inserted] = m_tracks.try_emplace(entityID);
        Track& track = it->second;
        if (inserted) { track.BasePosition = transform.Position; track.BaseScale = transform.Scale; }
        const auto finiteVector = [](const SSB::Vector3& v) {
            return SSB::Vector3{std::isfinite(v.X) ? v.X : 0.0f,
                std::isfinite(v.Y) ? v.Y : 0.0f, std::isfinite(v.Z) ? v.Z : 0.0f}; };
        track.Settings = settings;
        track.Settings.RotationDegreesPerSecond = finiteVector(settings.RotationDegreesPerSecond);
        track.Settings.PositionAmplitude = finiteVector(settings.PositionAmplitude);
        track.Settings.ScaleAmplitude = finiteVector(settings.ScaleAmplitude);
        track.Settings.FrequencyHz = std::clamp(std::isfinite(settings.FrequencyHz) ? settings.FrequencyHz : 1.0f, 0.0f, 100.0f);
        track.Settings.PlaybackSpeed = std::clamp(std::isfinite(settings.PlaybackSpeed) ? settings.PlaybackSpeed : 1.0f, 0.0f, 10.0f);
    }

    void AnimationSystem::Clear() noexcept
    {
        m_tracks.clear();
        m_clips.clear();
    }

    void AnimationSystem::SetClip(SSB::EntityID entityID, const AnimationClip& clip)
    {
        if(entityID==0||clip.Keys.empty()){m_clips.erase(entityID);return;}
        AnimationClip sanitized=clip;
        sanitized.PlaybackSpeed=std::clamp(std::isfinite(clip.PlaybackSpeed)?clip.PlaybackSpeed:1.0f,0.0f,10.0f);
        std::sort(sanitized.Keys.begin(),sanitized.Keys.end(),[](const auto& a,const auto& b){return a.Time<b.Time;});
        sanitized.Keys.erase(std::remove_if(sanitized.Keys.begin(),sanitized.Keys.end(),[](const auto& k){return !std::isfinite(k.Time)||k.Time<0;}),sanitized.Keys.end());
        if(sanitized.Keys.empty()){m_clips.erase(entityID);return;}
        auto [it,inserted]=m_clips.try_emplace(entityID);
        auto& track=it->second;
        bool changed=inserted||track.Clip.Keys.size()!=sanitized.Keys.size()||track.Clip.Name!=sanitized.Name||track.Clip.Loop!=sanitized.Loop;
        if(!changed)for(std::size_t i=0;i<sanitized.Keys.size();++i){const auto& a=track.Clip.Keys[i];const auto& b=sanitized.Keys[i];if(a.Time!=b.Time||a.Position.X!=b.Position.X||a.Position.Y!=b.Position.Y||a.Position.Z!=b.Position.Z||a.RotationDegrees.X!=b.RotationDegrees.X||a.RotationDegrees.Y!=b.RotationDegrees.Y||a.RotationDegrees.Z!=b.RotationDegrees.Z||a.Scale.X!=b.Scale.X||a.Scale.Y!=b.Scale.Y||a.Scale.Z!=b.Scale.Z){changed=true;break;}}
        if(changed)track.Time=0.0f;
        sanitized.Playing=clip.Playing; track.Clip=std::move(sanitized);
    }

    void AnimationSystem::PlayClip(SSB::EntityID entityID,bool restart) noexcept {auto it=m_clips.find(entityID);if(it!=m_clips.end()){if(restart)it->second.Time=0;it->second.Clip.Playing=true;}}
    void AnimationSystem::StopClip(SSB::EntityID entityID) noexcept {auto it=m_clips.find(entityID);if(it!=m_clips.end())it->second.Clip.Playing=false;}
    void AnimationSystem::CrossFadeClip(SSB::EntityID entityID,const AnimationClip& clip,const SSB::Transform& from,float fadeSeconds)
    {SetClip(entityID,clip);auto it=m_clips.find(entityID);if(it==m_clips.end())return;it->second.Clip.Playing=true;it->second.Time=0;it->second.FadeFrom=from;it->second.FadeDuration=std::clamp(std::isfinite(fadeSeconds)?fadeSeconds:0.0f,0.0f,30.0f);it->second.FadeTime=0;}

    void AnimationSystem::Update(float deltaTime, SSB::Scene& scene)
    {
        if (!std::isfinite(deltaTime) || deltaTime <= 0.0f)
            return;

        constexpr float toRadians = 0.017453292519943295f;
        for (auto& [entityID, track] : m_tracks)
        {
            SSB::SceneEntity* entity = scene.GetEntity(entityID);
            if (!entity || !entity->Active)
                continue;

            if (track.Settings.Paused) continue;
            const float dt = std::min(deltaTime, 0.1f) * track.Settings.PlaybackSpeed;
            const auto& rate = track.Settings.RotationDegreesPerSecond;
            const SSB::Vector3 delta{
                rate.X * dt * toRadians,
                rate.Y * dt * toRadians,
                rate.Z * dt * toRadians
            };
            entity->TransformData.Rotation =
                (entity->TransformData.Rotation *
                    SSB::Quaternion::FromEuler(delta)).Normalized();
            track.Phase = std::fmod(track.Phase + dt * track.Settings.FrequencyHz * 6.28318530718f,
                6.28318530718f);
            const float wave = std::sin(track.Phase);
            entity->TransformData.Position = track.BasePosition + track.Settings.PositionAmplitude * wave;
            entity->TransformData.Scale = track.BaseScale + track.Settings.ScaleAmplitude * wave;
        }

        for(auto& [entityID,track]:m_clips) {
            SSB::SceneEntity* entity=scene.GetEntity(entityID);
            if(!entity||!entity->Active||track.Clip.Keys.empty()||!track.Clip.Playing)continue;
            const float duration=track.Clip.Keys.back().Time;
            track.Time+=std::min(deltaTime,0.1f)*track.Clip.PlaybackSpeed;
            track.FadeTime+=std::min(deltaTime,0.1f);
            if(duration>0&&track.Time>duration){if(track.Clip.Loop)track.Time=std::fmod(track.Time,duration);else{track.Time=duration;track.Clip.Playing=false;}}
            const auto upper=std::upper_bound(track.Clip.Keys.begin(),track.Clip.Keys.end(),track.Time,[](float t,const TransformKeyframe& k){return t<k.Time;});
            const auto& b=upper==track.Clip.Keys.end()?track.Clip.Keys.back():*upper;
            const auto& a=upper==track.Clip.Keys.begin()?*upper:*(upper-1);
            const float span=b.Time-a.Time;const float t=span>1e-5f?std::clamp((track.Time-a.Time)/span,0.0f,1.0f):0.0f;
            const auto mix=[t](const SSB::Vector3& x,const SSB::Vector3& y){return x+(y-x)*t;};
            const SSB::Vector3 targetPosition=mix(a.Position,b.Position);
            const SSB::Vector3 targetScale=mix(a.Scale,b.Scale);
            const SSB::Vector3 rot=mix(a.RotationDegrees,b.RotationDegrees)*toRadians;
            const SSB::Quaternion targetRotation=SSB::Quaternion::FromEuler(rot).Normalized();
            const float blend=track.FadeDuration>0?std::clamp(track.FadeTime/track.FadeDuration,0.0f,1.0f):1.0f;
            entity->TransformData.Position=track.FadeDuration>0?track.FadeFrom.Position+(targetPosition-track.FadeFrom.Position)*blend:targetPosition;
            entity->TransformData.Scale=track.FadeDuration>0?track.FadeFrom.Scale+(targetScale-track.FadeFrom.Scale)*blend:targetScale;
            entity->TransformData.Rotation=track.FadeDuration>0?SSB::Quaternion::Slerp(track.FadeFrom.Rotation,targetRotation,blend):targetRotation;
        }
    }

    std::size_t AnimationSystem::GetAnimatedEntityCount() const noexcept
    {
        return m_tracks.size()+m_clips.size();
    }
}
