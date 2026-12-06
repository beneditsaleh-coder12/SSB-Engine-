#include "HomePanel.h"
#include "../Core/EditorContext.h"
#include <SSB/UI/Immediate.h>
namespace SSB::Editor {
void HomePanel::OnSSBUIRender(EditorContext& context) {
    if(!m_IsOpen)return;
    if(!SSB::UI::Immediate::Begin("Home",&m_IsOpen)){SSB::UI::Immediate::End();return;}
    SSB::UI::Immediate::Dummy(SSB::UI::Immediate::Float2(0,18));SSB::UI::Immediate::SetWindowFontScale(1.8f);SSB::UI::Immediate::TextColored(SSB::UI::Immediate::Float4(0.35f,0.72f,1.0f,1.0f),"SSB ENGINE");SSB::UI::Immediate::SetWindowFontScale(1.0f);
    SSB::UI::Immediate::TextWrapped("Welcome to your game development workspace. Create a scene, add objects, author animations and AI behaviours, then test them in Game.");
    SSB::UI::Immediate::Separator();
    if(SSB::UI::Immediate::Button("Open the editor workspace",SSB::UI::Immediate::Float2(-1,42))){m_IsOpen=false;context.SetStatusMessage("Editor workspace ready.");}
    SSB::UI::Immediate::Spacing();SSB::UI::Immediate::Text("Quick start");SSB::UI::Immediate::BulletText("Create > 3D Objects to add geometry.");SSB::UI::Immediate::BulletText("Create > Camera to set a primary game view.");SSB::UI::Immediate::BulletText("Create > Lights to add a Sun, Point, or Spot light.");SSB::UI::Immediate::BulletText("Animation > Clips / Keyframes to author transform clips.");
    SSB::UI::Immediate::Separator();SSB::UI::Immediate::Text("Current scene: %s",context.GetScene().GetName().c_str());SSB::UI::Immediate::Text("Entities: %zu",context.GetScene().GetEntityCount());
    if(!context.GetProjectRoot().empty())SSB::UI::Immediate::TextWrapped("Project: %s",context.GetProjectRoot().string().c_str());
    SSB::UI::Immediate::End();
}
}
