#include "SceneSettingsPanel.h"

#include "../Core/EditorContext.h"

#include <SSB/UI/Immediate.h>

namespace SSB::Editor
{
    void SceneSettingsPanel::OnSSBUIRender(EditorContext& context)
    {
        if (!m_IsOpen)
            return;


        if (SSB::UI::Immediate::Begin("Scene Settings", &m_IsOpen))
        {
            SSB::UI::Immediate::Text("Environment");

            SSB::UI::Immediate::Separator();

            SSB::UI::Immediate::ColorEdit3(
                "Ambient Color",
                m_AmbientColor
            );

            SSB::UI::Immediate::DragFloat(
                "Exposure",
                &m_Exposure,
                0.05f,
                0.0f,
                10.0f
            );

            SSB::UI::Immediate::Checkbox(
                "Environment Lighting",
                &m_UseEnvironmentLighting
            );

            SSB::UI::Immediate::Separator();
            SSB::UI::Immediate::Text("Physics World");
            auto& physics = context.GetScene().GetPhysicsWorldSettings();
            SSB::UI::Immediate::DragFloat3("Gravity", physics.Gravity, 0.05f);
            SSB::UI::Immediate::DragFloat("Fixed Time Step", &physics.FixedTimeStep,
                0.001f, 0.001f, 0.1f, "%.4f s");
            SSB::UI::Immediate::DragInt("Maximum Substeps", &physics.MaxSubSteps,
                1.0f, 1, 32);
            SSB::UI::Immediate::Checkbox("Show Physics Colliders",
                &context.GetDebugSettings().ShowPhysicsColliders);

            SSB::UI::Immediate::Separator();
            SSB::UI::Immediate::Text("Lighting Preview");
            SSB::UI::Immediate::TextDisabled("Up to 8 directional, point, or spot lights are evaluated.");
            SSB::UI::Immediate::Checkbox("Shadow maps", &context.GetScene().GetShadowsEnabled());
            SSB::UI::Immediate::TextDisabled("Directional lights can cast filtered shadows.");
            SSB::UI::Immediate::BeginDisabled();
            bool hardwareRayTracing = false;
            SSB::UI::Immediate::Checkbox("Hardware ray tracing", &hardwareRayTracing);
            SSB::UI::Immediate::EndDisabled();
            SSB::UI::Immediate::TextWrapped("Hardware ray tracing is not implemented in the current OpenGL renderer.");

            if (Engine* runtime = context.GetRuntime())
            {
                const auto& world = runtime->GetPhysicsWorld();
                SSB::UI::Immediate::Text("Runtime bodies: %llu",
                    static_cast<unsigned long long>(world.GetBodyCount()));
                SSB::UI::Immediate::Text("Active contacts: %llu",
                    static_cast<unsigned long long>(runtime->GetPhysicsContacts().size()));
                SSB::UI::Immediate::Text("AI agents: %llu",
                    static_cast<unsigned long long>(runtime->GetAISystem().GetAgentCount()));
                SSB::UI::Immediate::Text("Animated entities: %llu",
                    static_cast<unsigned long long>(runtime->GetAnimationSystem().GetAnimatedEntityCount()));
                SSB::UI::Immediate::Text("Runtime lights: %llu",
                    static_cast<unsigned long long>(runtime->GetLightingSystem().GetLights().size()));
            }
        }

        SSB::UI::Immediate::End();
    }
}
