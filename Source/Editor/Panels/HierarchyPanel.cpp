#include "HierarchyPanel.h"
#include "../Core/EditorContext.h"

#include <SSB/UI/Immediate.h>

namespace SSB::Editor
{
    void HierarchyPanel::OnSSBUIRender(EditorContext& context)
    {
        if (!m_IsOpen)
            return;

        EditorScene& scene = context.GetScene();
        EntitySelection& selection = context.GetEntitySelection();

        selection.Validate(scene);


        if (SSB::UI::Immediate::Begin("Hierarchy", &m_IsOpen))
        {
            const float spacing = SSB::UI::Immediate::GetStyle().ItemSpacing.x;
            const float availableWidth = SSB::UI::Immediate::GetContentRegionAvail().x;
            const float buttonWidth = (availableWidth - spacing) * 0.5f;

            // Bouton Create
            if (SSB::UI::Immediate::Button("+ Create", SSB::UI::Immediate::Float2(buttonWidth, 0.0f)))
                SSB::UI::Immediate::OpenPopup("CreateEntityMenu");

            // Bouton Delete
            SSB::UI::Immediate::SameLine();

            SSB::UI::Immediate::BeginDisabled(!

                selection.HasSelection());

            if (SSB::UI::Immediate::Button("- Delete", SSB::UI::Immediate::Float2(buttonWidth, 0.0f)))
            {
                const EntityID selectedID = selection.GetSelectedEntity();

                if (scene.DestroyEntity(selectedID))
                {
                    selection.Clear();
                    context.ClearSelection();
                    context.SetStatusMessage("Entity deleted.");
                }
            }

            SSB::UI::Immediate::EndDisabled();

            // Menu de création
            if (SSB::UI::Immediate::BeginPopup("CreateEntityMenu"))
            {
                const auto createPrimitive =
                    [&](EditorPrimitiveType type)
                    {
                        const EntityID id = scene.CreatePrimitive(type);

                        if (id != 0)
                        {
                            selection.Select(scene, id);

                            if (const EditorEntity* entity = scene.GetEntity(id))
                                context.SetSelectedPath(entity->Name);

                            context.SetStatusMessage("Primitive created.");
                        }
                                };

                if (SSB::UI::Immediate::BeginMenu("3D Objects"))
                {
                    if (SSB::UI::Immediate::MenuItem("Cube"))
                        createPrimitive(EditorPrimitiveType::Cube);

                    if (SSB::UI::Immediate::MenuItem("Plane"))
                        createPrimitive(EditorPrimitiveType::Plane);

                    if (SSB::UI::Immediate::MenuItem("Sphere"))
                        createPrimitive(EditorPrimitiveType::Sphere);

                    if (SSB::UI::Immediate::MenuItem("Capsule"))
                        createPrimitive(EditorPrimitiveType::Capsule);

                    if (SSB::UI::Immediate::MenuItem("Cylinder"))
                        createPrimitive(EditorPrimitiveType::Cylinder);

                    if (SSB::UI::Immediate::MenuItem("Cone"))
                        createPrimitive(EditorPrimitiveType::Cone);

                    SSB::UI::Immediate::EndMenu();

                }

                if (SSB::UI::Immediate::BeginMenu("Camera"))
                {
                    if (SSB::UI::Immediate::MenuItem("Game Camera")) {
                        const EntityID id = scene.CreateEntity("Game Camera");
                        for (EntityID otherID : scene.GetEntityOrder())
                            if (auto* other = scene.GetEntity(otherID))
                                other->Camera.Primary = false;
                        if (auto* camera = scene.GetEntity(id)) {
                            camera->Camera.Enabled = true;
                            camera->Camera.Primary = true;
                        }
                        selection.Select(scene, id);
                        context.SetSelectedPath("Game Camera");
                        context.SetStatusMessage("Primary game camera created.");
                    }
                    SSB::UI::Immediate::EndMenu();
                }

                if (SSB::UI::Immediate::BeginMenu("Lights"))
                {
                    const auto createLight = [&](const char* name, EditorLightType type) {
                        const EntityID id = scene.CreateEntity(name);
                        if (auto* light = scene.GetEntity(id)) {
                            light->Light.Enabled = true;
                            light->Light.Type = type;
                            light->Light.CastShadows = type == EditorLightType::Directional;
                        }
                        selection.Select(scene, id);
                        context.SetSelectedPath(name);
                        context.SetStatusMessage("Light created. Configure it in Inspector.");
                    };
                    if (SSB::UI::Immediate::MenuItem("Sun (Directional)"))
                        createLight("Sun", EditorLightType::Directional);
                    if (SSB::UI::Immediate::MenuItem("Point Light"))
                        createLight("Point Light", EditorLightType::Point);
                    if (SSB::UI::Immediate::MenuItem("Spot Light"))
                        createLight("Spot Light", EditorLightType::Spot);
                    SSB::UI::Immediate::EndMenu();
                }

                if (SSB::UI::Immediate::MenuItem("Empty Entity"))
                {
                    const EntityID id = scene.CreateEntity("Entity");

                    selection.Select(scene, id);
                    context.SetSelectedPath("Entity");
                    context.SetStatusMessage("Entity created.");
                }

                SSB::UI::Immediate::EndPopup();
            }

            SSB::UI::Immediate::Separator();

            SSB::UI::Immediate::TextDisabled(
                "Scene Objects: %zu",
                scene.GetEntityCount()
            );

            SSB::UI::Immediate::Separator();

            // Liste des entités
            for (EntityID id : scene.GetEntityOrder())
            {
                EditorEntity* entity = scene.GetEntity(id);

                if (!entity)
                    continue;

                SSB::UI::Immediate::PushID(static_cast<int>(id));

                if (SSB::UI::Immediate::Selectable(

                    entity->Name.c_str(),
                    selection.IsSelected(id)))
                {
                    selection.Select(scene, id);
                    context.SetSelectedPath(entity->Name);
                    context.SetStatusMessage("Selected: " + entity->Name);
                }

                SSB::UI::Immediate::PopID();
            }
        }

        SSB::UI::Immediate::End();
    }
}

