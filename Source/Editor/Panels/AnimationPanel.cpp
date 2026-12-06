#include "AnimationPanel.h"
#include "../Core/EditorContext.h"
#include <SSB/UI/Immediate.h>
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <SSB/Animation/AnimationClipIO.h>

namespace SSB::Editor {
void AnimationPanel::OnSSBUIRender(EditorContext& context)
{
    if (!m_IsOpen) return;
    if (!SSB::UI::Immediate::Begin("Animation", &m_IsOpen)) { SSB::UI::Immediate::End(); return; }
    auto& scene=context.GetScene();
    if(SSB::UI::Immediate::BeginTabBar("AnimationWorkspace")) {
        if(SSB::UI::Immediate::BeginTabItem("Tracks")) {
            SSB::UI::Immediate::TextDisabled("Procedural tracks and runtime playback");
            if(SSB::UI::Immediate::BeginChild("AnimationEntityList",SSB::UI::Immediate::Float2(0,100),true))for(EntityID id:scene.GetEntityOrder()) {
                auto* e=scene.GetEntity(id);if(!e)continue;const bool selected=context.GetEntitySelection().GetSelectedEntity()==id;
                SSB::UI::Immediate::PushID(static_cast<int>(id&0x7fffffff));SSB::UI::Immediate::Checkbox("##enabled",&e->SpinAnimation.Enabled);SSB::UI::Immediate::SameLine();if(SSB::UI::Immediate::Selectable(e->Name.c_str(),selected))context.GetEntitySelection().Select(scene,id);SSB::UI::Immediate::PopID();
            }
            SSB::UI::Immediate::EndChild();
            const EntityID id=context.GetEntitySelection().GetSelectedEntity();auto* e=scene.GetEntity(id);
            if(e){auto& a=e->SpinAnimation;SSB::UI::Immediate::Separator();SSB::UI::Immediate::Checkbox("Enabled",&a.Enabled);SSB::UI::Immediate::BeginDisabled(!a.Enabled);SSB::UI::Immediate::Checkbox("Paused",&a.Paused);SSB::UI::Immediate::DragFloat("Playback speed",&a.PlaybackSpeed,0.01f,0,10,"%.2fx");SSB::UI::Immediate::DragFloat("Frequency",&a.FrequencyHz,0.01f,0,20,"%.2f Hz");SSB::UI::Immediate::DragFloat3("Rotation (deg/s)",a.DegreesPerSecond,1,-720,720);SSB::UI::Immediate::DragFloat3("Position amplitude",a.PositionAmplitude,0.01f,-100,100);SSB::UI::Immediate::DragFloat3("Scale amplitude",a.ScaleAmplitude,0.01f,-5,5);SSB::UI::Immediate::EndDisabled();if(SSB::UI::Immediate::Button("Reset procedural track"))a={};}
            else SSB::UI::Immediate::TextDisabled("Select an entity in Hierarchy or Viewport.");
            SSB::UI::Immediate::EndTabItem();
        }
        if(SSB::UI::Immediate::BeginTabItem("Clips / Keyframes")) {
            SSB::UI::Immediate::TextWrapped("Create transform clips by recording the selected object's current transform at timeline times. Clips play in the runtime.");
            const EntityID id=context.GetEntitySelection().GetSelectedEntity();auto* e=scene.GetEntity(id);
            if(!e)SSB::UI::Immediate::TextDisabled("Select an entity to author a clip.");
            else {
                if(m_clipOwner!=id){std::snprintf(m_clipName,sizeof(m_clipName),"%s",e->AnimationClipName.c_str());m_clipOwner=id;m_timelineTime=0.0f;}
                SSB::UI::Immediate::InputText("Clip name",m_clipName,sizeof(m_clipName));
                if(m_clipName[0])e->AnimationClipName=m_clipName;
                SSB::UI::Immediate::Checkbox("Loop",&e->AnimationClipLoop);SSB::UI::Immediate::SameLine();SSB::UI::Immediate::Checkbox("Play in runtime",&e->AnimationClipPlaying);
                SSB::UI::Immediate::DragFloat("Cross-fade (s)",&e->AnimationCrossFadeSeconds,0.01f,0.0f,5.0f);
                if(SSB::UI::Immediate::Button("Request cross-fade in runtime")){e->AnimationClipPlaying=true;e->AnimationRequestCrossFade=true;}
                SSB::UI::Immediate::DragFloat("Timeline time (s)",&m_timelineTime,0.05f,0.0f,600.0f,"%.2f");
                if(SSB::UI::Immediate::Button("Add keyframe from current transform")) {
                    EditorAnimationKeyframe k{};k.Time=m_timelineTime;
                    std::copy_n(e->Transform.Position,3,k.Position);std::copy_n(e->Transform.Rotation,3,k.RotationDegrees);std::copy_n(e->Transform.Scale,3,k.Scale);
                    auto it=std::lower_bound(e->AnimationKeys.begin(),e->AnimationKeys.end(),k.Time,[](const auto& a,float t){return a.Time<t;});
                    if(it!=e->AnimationKeys.end()&&std::abs(it->Time-k.Time)<0.001f)*it=k;else e->AnimationKeys.insert(it,k);
                }
                SSB::UI::Immediate::SameLine();if(SSB::UI::Immediate::Button("Clear clip")){e->AnimationKeys.clear();e->AnimationClipPlaying=false;}
                SSB::UI::Immediate::SetNextItemWidth(260);SSB::UI::Immediate::InputText("Clip asset path",m_assetPath,sizeof(m_assetPath));
                if(SSB::UI::Immediate::Button("Save Clip Asset")) {
                    SSB::Animation::AnimationClip asset{};asset.Name=e->AnimationClipName;asset.Loop=e->AnimationClipLoop;
                    for(const auto& k:e->AnimationKeys)asset.Keys.push_back({k.Time,{k.Position[0],k.Position[1],k.Position[2]},{k.RotationDegrees[0],k.RotationDegrees[1],k.RotationDegrees[2]},{k.Scale[0],k.Scale[1],k.Scale[2]}});
                    std::filesystem::path path(m_assetPath);if(path.is_relative()&&!context.GetProjectRoot().empty())path=context.GetProjectRoot()/path;
                    std::string error;if(SSB::Animation::AnimationClipIO::Save(path,asset,error))context.AddLog(EditorLogLevel::Info,"Animation clip saved: "+path.string());else context.AddLog(EditorLogLevel::Error,"Animation clip save failed: "+error);
                }
                SSB::UI::Immediate::SameLine();if(SSB::UI::Immediate::Button("Load Clip Asset")) {
                    std::filesystem::path path(m_assetPath);if(path.is_relative()&&!context.GetProjectRoot().empty())path=context.GetProjectRoot()/path;
                    SSB::Animation::AnimationClip asset{};std::string error;
                    if(SSB::Animation::AnimationClipIO::Load(path,asset,error)) {
                        e->AnimationClipName=asset.Name;e->AnimationClipLoop=asset.Loop;e->AnimationClipPlaying=false;e->AnimationKeys.clear();
                        for(const auto& k:asset.Keys)e->AnimationKeys.push_back({k.Time,{k.Position.X,k.Position.Y,k.Position.Z},{k.RotationDegrees.X,k.RotationDegrees.Y,k.RotationDegrees.Z},{k.Scale.X,k.Scale.Y,k.Scale.Z}});
                        std::snprintf(m_clipName,sizeof(m_clipName),"%s",asset.Name.c_str());context.AddLog(EditorLogLevel::Info,"Animation clip loaded: "+path.string());
                    } else context.AddLog(EditorLogLevel::Error,"Animation clip load failed: "+error);
                }
                SSB::UI::Immediate::Separator();SSB::UI::Immediate::Text("Keyframes: %zu",e->AnimationKeys.size());
                for(std::size_t i=0;i<e->AnimationKeys.size();++i){auto& k=e->AnimationKeys[i];SSB::UI::Immediate::PushID(static_cast<int>(i));SSB::UI::Immediate::SetNextItemWidth(75);SSB::UI::Immediate::DragFloat("Time",&k.Time,0.02f,0,600,"%.2f s");SSB::UI::Immediate::SameLine();SSB::UI::Immediate::Text("P %.1f %.1f %.1f",k.Position[0],k.Position[1],k.Position[2]);SSB::UI::Immediate::SameLine();SSB::UI::Immediate::Text("R %.0f %.0f %.0f",k.RotationDegrees[0],k.RotationDegrees[1],k.RotationDegrees[2]);SSB::UI::Immediate::SameLine();if(SSB::UI::Immediate::SmallButton("Use time"))m_timelineTime=k.Time;SSB::UI::Immediate::SameLine();if(SSB::UI::Immediate::SmallButton("Delete")){e->AnimationKeys.erase(e->AnimationKeys.begin()+static_cast<std::ptrdiff_t>(i));SSB::UI::Immediate::PopID();break;}SSB::UI::Immediate::PopID();}
                if(Engine* runtime=context.GetRuntime())SSB::UI::Immediate::Text("Runtime: %llu procedural tracks, %llu clips",static_cast<unsigned long long>(runtime->GetAnimationSystem().GetAnimatedEntityCount()),static_cast<unsigned long long>(runtime->GetAnimationSystem().GetClipCount()));
            }
            SSB::UI::Immediate::EndTabItem();
        }
        SSB::UI::Immediate::EndTabBar();
    }
    SSB::UI::Immediate::End();
}
}
