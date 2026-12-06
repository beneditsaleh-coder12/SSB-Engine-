#include "EditorSceneSerializer.h"
#include "SceneHierachy.h"

#include <fstream>
#include <iomanip>
#include <unordered_map>

namespace SSB::Editor {
namespace {
template<class... T> bool Read(std::istream& in,const char* expected,T&&... values) {
    std::string key;
    if (!(in >> key) || key != expected)
        return false;
    return (static_cast<bool>(in >> values) && ...);
}
struct StoredEntity { EntityID OldID{},Parent{}; EditorEntity Data{}; };
}

bool EditorSceneSerializer::Save(const EditorScene& scene,const std::filesystem::path& file,
    const std::filesystem::path& root,std::string& error) {
    error.clear();std::error_code ec;std::filesystem::create_directories(file.parent_path(),ec);
    if(ec){error="Cannot create scene folder: "+ec.message();return false;}
    std::ofstream out(file,std::ios::trunc);if(!out){error="Cannot write scene file: "+file.string();return false;}
    out<<std::setprecision(9)<<"SSB_SCENE\nVersion 2\nName "<<std::quoted(scene.GetName())<<"\nShadows "<<scene.GetShadowsEnabled()<<'\n';
    const auto& w=scene.GetPhysicsWorldSettings();out<<"World "<<w.Gravity[0]<<' '<<w.Gravity[1]<<' '<<w.Gravity[2]<<' '<<w.FixedTimeStep<<' '<<w.MaxSubSteps<<'\n';
    out<<"Count "<<scene.GetEntityCount()<<'\n';
    for(EntityID id:scene.GetEntityOrder()) {const auto* e=scene.GetEntity(id);if(!e)continue;
        out<<"Entity "<<e->ID<<' '<<std::quoted(e->Name)<<' '<<e->ParentID<<' '<<static_cast<int>(e->PrimitiveType)<<' '<<e->Active<<'\n';
        out<<"Transform";for(float v:e->Transform.Position)out<<' '<<v;for(float v:e->Transform.Rotation)out<<' '<<v;for(float v:e->Transform.Scale)out<<' '<<v;out<<'\n';
        const auto& p=e->Physics;out<<"Physics "<<p.RigidbodyEnabled<<' '<<static_cast<int>(p.RigidbodyType)<<' '<<p.ColliderEnabled<<' '<<static_cast<int>(p.ColliderType)<<' '<<p.IsTrigger<<' '<<p.Mass<<' '<<p.GravityScale<<' '<<p.LinearDamping<<' '<<p.StaticFriction<<' '<<p.DynamicFriction<<' '<<p.Restitution<<'\n';
        const auto& c=e->CharacterController;out<<"Controller "<<c.Enabled<<' '<<c.MoveSpeed<<' '<<c.JumpForce<<'\n';
        const auto& a=e->AI;out<<"AI "<<a.Enabled<<' '<<static_cast<int>(a.Behavior)<<' '<<a.TargetEntity<<' '<<a.MoveSpeed<<' '<<a.PatrolRadius<<' '<<a.StopDistance<<' '<<a.SightRadius<<' '<<a.Acceleration<<' '<<a.WanderRadius<<'\n';
        const auto& cam=e->Camera;out<<"Camera "<<cam.Enabled<<' '<<cam.Primary<<' '<<cam.FieldOfViewDegrees<<' '<<cam.NearPlane<<' '<<cam.FarPlane<<'\n';
        const auto& s=e->SpinAnimation;out<<"Motion "<<s.Enabled;for(float v:s.DegreesPerSecond)out<<' '<<v;for(float v:s.PositionAmplitude)out<<' '<<v;for(float v:s.ScaleAmplitude)out<<' '<<v;out<<' '<<s.FrequencyHz<<' '<<s.PlaybackSpeed<<' '<<s.Paused<<'\n';
        out<<"Clip "<<std::quoted(e->AnimationClipName)<<' '<<e->AnimationClipLoop<<' '<<e->AnimationClipPlaying<<' '<<e->AnimationCrossFadeSeconds<<'\n';
        out<<"Keys "<<e->AnimationKeys.size()<<'\n';for(const auto& k:e->AnimationKeys){out<<"Key "<<k.Time;for(float v:k.Position)out<<' '<<v;for(float v:k.RotationDegrees)out<<' '<<v;for(float v:k.Scale)out<<' '<<v;out<<'\n';}
        const auto& m=e->Material;out<<"Material";for(float v:m.BaseColor)out<<' '<<v;out<<' '<<m.AmbientStrength<<' '<<m.Roughness<<' '<<m.Metallic<<'\n';
        std::string texture=m.AlbedoTexturePath;if(!texture.empty()&&!root.empty()){const auto path=std::filesystem::path(texture);if(path.is_absolute()){auto relative=std::filesystem::relative(path,root,ec);if(!ec&&!relative.empty()&&*relative.begin()!="..")texture=relative.generic_string();ec.clear();}}
        out<<"Texture "<<std::quoted(texture)<<'\n';
        const auto& l=e->Light;out<<"Light "<<l.Enabled<<' '<<static_cast<int>(l.Type)<<' '<<l.Color[0]<<' '<<l.Color[1]<<' '<<l.Color[2]<<' '<<l.Intensity<<' '<<l.Range<<' '<<l.InnerConeDegrees<<' '<<l.OuterConeDegrees<<' '<<l.CastShadows<<'\n';
        std::string model=e->ModelAssetPath;if(!model.empty()&&!root.empty()){const auto path=std::filesystem::path(model);if(path.is_absolute()){auto relative=std::filesystem::relative(path,root,ec);if(!ec&&!relative.empty()&&*relative.begin()!="..")model=relative.generic_string();ec.clear();}}
        out<<"Model "<<std::quoted(model)<<'\n';
        out<<"Script "<<std::quoted(e->ScriptClassName)<<"\nEndEntity\n";
    }
    out.flush();if(!out){error="Failed while writing scene data.";return false;}return true;
}

bool EditorSceneSerializer::Load(const std::filesystem::path& file,EditorScene& scene,
    const std::filesystem::path& root,std::string& error) {
    error.clear();std::ifstream in(file);if(!in){error="Cannot read scene file: "+file.string();return false;}
    std::string signature,name;if(!std::getline(in,signature)||signature!="SSB_SCENE"){error="Invalid scene file signature.";return false;}
    unsigned version=0;int shadows=1;EditorPhysicsWorldSettings world{};std::size_t count=0;
    if(!Read(in,"Version",version)||(version!=1&&version!=2)||!Read(in,"Name",std::quoted(name))||!Read(in,"Shadows",shadows)||!Read(in,"World",world.Gravity[0],world.Gravity[1],world.Gravity[2],world.FixedTimeStep,world.MaxSubSteps)||!Read(in,"Count",count)||count>100000){error="Unsupported or malformed scene header.";return false;}
    std::vector<StoredEntity> stored;stored.reserve(count);
    for(std::size_t n=0;n<count;++n){StoredEntity item{};int primitive=0,bodyType=0,colliderType=0,behavior=0,lightType=0;int active=1;
        if(!Read(in,"Entity",item.OldID,std::quoted(item.Data.Name),item.Parent,primitive,active)){error="Malformed scene entity record.";return false;}
        item.Data.PrimitiveType=static_cast<EditorPrimitiveType>(primitive);item.Data.Active=active!=0;
        auto& t=item.Data.Transform;if(!Read(in,"Transform",t.Position[0],t.Position[1],t.Position[2],t.Rotation[0],t.Rotation[1],t.Rotation[2],t.Scale[0],t.Scale[1],t.Scale[2])){error="Malformed entity transform.";return false;}
        auto& p=item.Data.Physics;int re=0,ce=0,tr=0;if(!Read(in,"Physics",re,bodyType,ce,colliderType,tr,p.Mass,p.GravityScale,p.LinearDamping,p.StaticFriction,p.DynamicFriction,p.Restitution)){error="Malformed physics component.";return false;}p.RigidbodyEnabled=re!=0;p.RigidbodyType=static_cast<EditorRigidbodyType>(bodyType);p.ColliderEnabled=ce!=0;p.ColliderType=static_cast<EditorColliderType>(colliderType);p.IsTrigger=tr!=0;
        auto& c=item.Data.CharacterController;int enabled=0;if(!Read(in,"Controller",enabled,c.MoveSpeed,c.JumpForce)){error="Malformed controller component.";return false;}c.Enabled=enabled!=0;
        auto& a=item.Data.AI;int ai=0;if(!Read(in,"AI",ai,behavior,a.TargetEntity,a.MoveSpeed,a.PatrolRadius,a.StopDistance,a.SightRadius,a.Acceleration,a.WanderRadius)){error="Malformed AI component.";return false;}a.Enabled=ai!=0;a.Behavior=static_cast<EditorAIBehavior>(behavior);
        auto& cam=item.Data.Camera;int camEnabled=0,primary=0;if(!Read(in,"Camera",camEnabled,primary,cam.FieldOfViewDegrees,cam.NearPlane,cam.FarPlane)){error="Malformed camera component.";return false;}cam.Enabled=camEnabled!=0;cam.Primary=primary!=0;
        auto& s=item.Data.SpinAnimation;int spin=0,paused=0;if(!Read(in,"Motion",spin,s.DegreesPerSecond[0],s.DegreesPerSecond[1],s.DegreesPerSecond[2],s.PositionAmplitude[0],s.PositionAmplitude[1],s.PositionAmplitude[2],s.ScaleAmplitude[0],s.ScaleAmplitude[1],s.ScaleAmplitude[2],s.FrequencyHz,s.PlaybackSpeed,paused)){error="Malformed animation motion.";return false;}s.Enabled=spin!=0;s.Paused=paused!=0;
        int loop=0,playing=0;if(!Read(in,"Clip",std::quoted(item.Data.AnimationClipName),loop,playing,item.Data.AnimationCrossFadeSeconds)){error="Malformed animation clip.";return false;}item.Data.AnimationClipLoop=loop!=0;item.Data.AnimationClipPlaying=playing!=0;
        std::size_t keys=0;if(!Read(in,"Keys",keys)||keys>1000000){error="Malformed animation key count.";return false;}item.Data.AnimationKeys.resize(keys);for(auto& k:item.Data.AnimationKeys)if(!Read(in,"Key",k.Time,k.Position[0],k.Position[1],k.Position[2],k.RotationDegrees[0],k.RotationDegrees[1],k.RotationDegrees[2],k.Scale[0],k.Scale[1],k.Scale[2])){error="Malformed animation key.";return false;}
        auto& m=item.Data.Material;if(!Read(in,"Material",m.BaseColor[0],m.BaseColor[1],m.BaseColor[2],m.BaseColor[3],m.AmbientStrength,m.Roughness,m.Metallic)){error="Malformed material component.";return false;}
        if(version>=2){if(!Read(in,"Texture",std::quoted(m.AlbedoTexturePath))){error="Malformed material texture reference.";return false;}if(!m.AlbedoTexturePath.empty()&&!root.empty()&&std::filesystem::path(m.AlbedoTexturePath).is_relative())m.AlbedoTexturePath=(root/m.AlbedoTexturePath).lexically_normal().string();}
        auto& l=item.Data.Light;int le=0,cast=0;if(!Read(in,"Light",le,lightType,l.Color[0],l.Color[1],l.Color[2],l.Intensity,l.Range,l.InnerConeDegrees,l.OuterConeDegrees,cast)){error="Malformed light component.";return false;}l.Enabled=le!=0;l.Type=static_cast<EditorLightType>(lightType);l.CastShadows=cast!=0;
        if(!Read(in,"Model",std::quoted(item.Data.ModelAssetPath))){error="Malformed model reference.";return false;}if(!item.Data.ModelAssetPath.empty()&&!root.empty()&&std::filesystem::path(item.Data.ModelAssetPath).is_relative())item.Data.ModelAssetPath=(root/item.Data.ModelAssetPath).lexically_normal().string();
        if(version>=2&&!Read(in,"Script",std::quoted(item.Data.ScriptClassName))){error="Malformed native script reference.";return false;}
        std::string end;if(!(in>>end)||end!="EndEntity"){error="Malformed scene entity terminator.";return false;}stored.push_back(std::move(item));
    }
    EditorScene loaded(name);loaded.GetPhysicsWorldSettings()=world;loaded.GetShadowsEnabled()=shadows!=0;std::unordered_map<EntityID,EntityID> ids;ids.reserve(count);
    for(auto& item:stored){if(ids.contains(item.OldID)){error="Duplicate scene entity identifier.";return false;}const EntityID id=loaded.CreateEntity(item.Data.Name);auto* entity=loaded.GetEntity(id);const EntityID newID=entity->ID;*entity=std::move(item.Data);entity->ID=newID;entity->ParentID=0;entity->Children.clear();ids.emplace(item.OldID,newID);}
    SceneHierarchy hierarchy(loaded);for(const auto& item:stored){const auto child=ids.find(item.OldID);if(item.Parent==0)continue;const auto parent=ids.find(item.Parent);if(child==ids.end()||parent==ids.end()||!hierarchy.SetParent(child->second,parent->second)){error="Invalid scene hierarchy.";return false;}}
    for(const auto& item:stored)if(item.Data.AI.TargetEntity){const auto entity=loaded.GetEntity(ids[item.OldID]);const auto target=ids.find(item.Data.AI.TargetEntity);if(entity)entity->AI.TargetEntity=target==ids.end()?0:target->second;}
    scene=std::move(loaded);return true;
}
}
