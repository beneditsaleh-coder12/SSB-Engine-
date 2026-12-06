#include "AIPanel.h"
#include "../Core/EditorContext.h"
#include <SSB/UI/Immediate.h>

namespace SSB::Editor {
void AIPanel::OnSSBUIRender(EditorContext& context) {
    if(!m_IsOpen)return;
    if(!SSB::UI::Immediate::Begin("AI",&m_IsOpen)){SSB::UI::Immediate::End();return;}
    auto& scene=context.GetScene();
    SSB::UI::Immediate::Text("AI Agents");SSB::UI::Immediate::TextDisabled("Select an entity and configure its runtime behaviour.");
    if(SSB::UI::Immediate::BeginChild("AIEntityList",SSB::UI::Immediate::Float2(0,115),true))for(EntityID id:scene.GetEntityOrder()){
        auto* e=scene.GetEntity(id);if(!e)continue;SSB::UI::Immediate::PushID(static_cast<int>(id&0x7fffffff));
        SSB::UI::Immediate::Checkbox("##enabled",&e->AI.Enabled);SSB::UI::Immediate::SameLine();
        if(SSB::UI::Immediate::Selectable(e->Name.c_str(),context.GetEntitySelection().GetSelectedEntity()==id))context.GetEntitySelection().Select(scene,id);
        SSB::UI::Immediate::PopID();
    }
    SSB::UI::Immediate::EndChild();
    auto* e=scene.GetEntity(context.GetEntitySelection().GetSelectedEntity());
    if(!e){SSB::UI::Immediate::TextDisabled("Select an agent from the list or Hierarchy.");SSB::UI::Immediate::End();return;}
    SSB::UI::Immediate::Separator();SSB::UI::Immediate::Text("Agent: %s",e->Name.c_str());SSB::UI::Immediate::Checkbox("AI enabled",&e->AI.Enabled);
    static constexpr const char* behaviors[]={"Idle","Patrol","Seek","Flee","Wander","Guard","Navigation"};
    int mode=static_cast<int>(e->AI.Behavior);if(SSB::UI::Immediate::Combo("Behavior",&mode,behaviors,SSB_ARRAYSIZE(behaviors)))e->AI.Behavior=static_cast<EditorAIBehavior>(mode);
    SSB::UI::Immediate::DragFloat("Move speed",&e->AI.MoveSpeed,0.1f,0,100);
    SSB::UI::Immediate::DragFloat("Acceleration",&e->AI.Acceleration,0.25f,0,500);
    if(e->AI.Behavior==EditorAIBehavior::Patrol)SSB::UI::Immediate::DragFloat("Patrol radius",&e->AI.PatrolRadius,0.1f,0,1000);
    if(e->AI.Behavior==EditorAIBehavior::Wander)SSB::UI::Immediate::DragFloat("Wander radius",&e->AI.WanderRadius,0.1f,0,1000);
    const bool needsTarget=e->AI.Behavior==EditorAIBehavior::SeekTarget||e->AI.Behavior==EditorAIBehavior::FleeTarget||e->AI.Behavior==EditorAIBehavior::NavigateToTarget;
    if(needsTarget){
        if(SSB::UI::Immediate::BeginCombo("Target",scene.GetEntity(e->AI.TargetEntity)?scene.GetEntity(e->AI.TargetEntity)->Name.c_str():"Select target")){
            for(EntityID id:scene.GetEntityOrder()){if(id==e->ID)continue;const auto* candidate=scene.GetEntity(id);if(!candidate)continue;if(SSB::UI::Immediate::Selectable(candidate->Name.c_str(),e->AI.TargetEntity==id))e->AI.TargetEntity=id;}
            SSB::UI::Immediate::EndCombo();
        }
    }
    if(e->AI.Behavior==EditorAIBehavior::SeekTarget||e->AI.Behavior==EditorAIBehavior::FleeTarget)SSB::UI::Immediate::DragFloat("Sight radius",&e->AI.SightRadius,0.1f,0,10000);
    if(e->AI.Behavior==EditorAIBehavior::NavigateToTarget)SSB::UI::Immediate::TextDisabled("Navigation agents follow paths around baked solid geometry.");
    if(Engine* runtime=context.GetRuntime()){
        auto& navigation=runtime->GetAISystem().GetNavigationSystem();
        SSB::UI::Immediate::Separator();SSB::UI::Immediate::Text("Runtime AI agents: %zu",runtime->GetAISystem().GetAgentCount());
        SSB::UI::Immediate::Text("Navigation grid: %s • %zu walkable cells",navigation.IsBaked()?"baked":"not baked",navigation.GetWalkableCellCount());
        if(SSB::UI::Immediate::Button("Bake / Rebuild Navigation")){const bool ok=navigation.Bake(runtime->GetScene());context.SetStatusMessage(ok?"Navigation grid baked for runtime.":"Navigation grid bake failed.");}
        if(auto* blackboard=runtime->GetAISystem().GetBlackboard(e->ID)){
            SSB::UI::Immediate::Text("Blackboard keys: %zu",blackboard->GetSize());
            if(const auto visible=blackboard->Get<bool>("TargetVisible"))SSB::UI::Immediate::Text("Target visible: %s",*visible?"yes":"no");
        }
    }else SSB::UI::Immediate::TextDisabled("Start Play to run agents and bake navigation for runtime.");
    SSB::UI::Immediate::End();
}
}
