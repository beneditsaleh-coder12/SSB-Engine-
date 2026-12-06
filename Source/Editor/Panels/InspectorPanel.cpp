#include "InspectorPanel.h"

#include "../Core/EditorContext.h"
#include "../Assets/AssetDragDrop.h"
#include "../Renderer/TextureAssetCache.h"

#include <SSB/UI/Immediate.h>

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <filesystem>

namespace SSB::Editor
{
    void InspectorPanel::OnSSBUIRender(
        EditorContext& context

    )
    {
        if (!m_IsOpen)
            return;

        if (SSB::UI::Immediate::Begin("Inspector", &m_IsOpen))
        {
            EditorScene& scene = context.GetScene();

            EntitySelection& selection =
                context.GetEntitySelection();

            selection.Validate(scene);

            if (!selection.HasSelection())
            {
                SSB::UI::Immediate::TextDisabled("No object selected.");
            }

            else
            {
                EditorEntity* entity =
                    scene.GetEntity(
                        selection.GetSelectedEntity()
                    );

                if (!entity)
                {
                    selection.Clear();
                    context.ClearSelection();

                    SSB::UI::Immediate::TextDisabled(
                        "Selected entity no longer exists."
                    );
                }
                else
                {
                    char nameBuffer[128]{};

                    std::snprintf(
                        nameBuffer,
                        sizeof(nameBuffer),
                        "%s",
                        entity->Name.c_str()
                    );

                    if (SSB::UI::Immediate::InputText(
                        "Name",
                        nameBuffer,
                        sizeof(nameBuffer)
                    ))
                    {
                        entity->Name = nameBuffer;

                        context.SetSelectedPath(
                            entity->Name
                        );
                    }

                    SSB::UI::Immediate::SameLine();


                    SSB::UI::Immediate::Checkbox(
                        "Active",
                        &entity->Active
                    );

                    // Transform
                    SSB::UI::Immediate::Separator();
                    SSB::UI::Immediate::Text("Transform");

                    SSB::UI::Immediate::DragFloat3(
                        "Position",
                        entity->Transform.Position,
                        0.1f
                    );

                    SSB::UI::Immediate::DragFloat3(
                        "Rotation",
                        entity->Transform.Rotation,
                        0.5f
                    );


                    SSB::UI::Immediate::DragFloat3(
                        "Scale",
                        entity->Transform.Scale,
                        0.01f,
                        0.001f,
                        1000.0f
                    );

                    // Physics
                    SSB::UI::Immediate::Separator();
                    SSB::UI::Immediate::Text("Physics");

                    // Rigidbody
                    SSB::UI::Immediate::Checkbox(
                        "Enable Rigidbody",
                        &entity->Physics.RigidbodyEnabled
                    );

                    if (entity -> Physics.RigidbodyEnabled)
                    {
                        SSB::UI::Immediate::Indent();

                        static constexpr const char*
                            bodyTypes[] =
                        {
                            "Static",
                            "Dynamic",
                            "Kinematic"
                        };

                        int bodyType =
                            static_cast<int>(
                                entity->Physics.RigidbodyType
                                );

                        if (SSB::UI::Immediate::Combo(
                            "Body Type",
                            &bodyType,

                            bodyTypes,
                            SSB_ARRAYSIZE(bodyTypes)
                        ))
                        {
                            entity->Physics.RigidbodyType =
                                static_cast<EditorRigidbodyType>(
                                    bodyType
                                    );
                        }

                        SSB::UI::Immediate::DragFloat(
                            "Mass",
                            &entity->Physics.Mass,
                            0.1f,
                            0.001f,
                            100000.0f
                        );

                        SSB::UI::Immediate::DragFloat(
                            "Gravity Scale",
                            &entity->Physics.GravityScale,
                            0.05f,
                            -10.0f,
                            10.0f
                        );

                        SSB::UI::Immediate::DragFloat(
                            "Linear Damping",
                            &entity->Physics.LinearDamping,
                            0.01f,
                            0.0f,
                            100.0f
                        );

                        SSB::UI::Immediate::Unindent();

                    }

                    // Collider
                    SSB::UI::Immediate::Separator();

                    SSB::UI::Immediate::Checkbox(
                        "Enable Collider",
                        &entity->Physics.ColliderEnabled
                    );

                    if (entity->Physics.ColliderEnabled)
                    {
                        SSB::UI::Immediate::Indent();

                        static constexpr const char*
                            colliderNames[] =
                        {
                            "Box 3D",
                            "Sphere 3D",

                            "Capsule 3D",
                            "Cylinder 3D",
                            "Plane 3D",
                            "Convex Mesh 3D",
                            "Triangle Mesh 3D",
                            "Box 2D",
                            "Circle 2D",
                            "Capsule 2D",
                            "Polygon 2D"
                        };

                        int colliderType =
                            static_cast<int>(
                                entity->Physics.ColliderType
                                );

                        if (SSB::UI::Immediate::Combo(
                            "Collider Shape",
                            &colliderType,
                            colliderNames,

                            SSB_ARRAYSIZE(colliderNames)
                        ))
                        {
                            entity->Physics.ColliderType =
                                static_cast<EditorColliderType>(
                                    colliderType
                                    );
                        }

                        SSB::UI::Immediate::Checkbox(
                            "Is Trigger",
                            &entity->Physics.IsTrigger
                        );

                        SSB::UI::Immediate::DragFloat(
                            "Static Friction",
                            &entity->Physics.StaticFriction,
                            0.01f,
                            0.0f,
                            2.0f
                        );
                        SSB::UI::Immediate::DragFloat(
                            "Dynamic Friction",
                            &entity->Physics.DynamicFriction,
                            0.01f,
                            0.0f,
                            2.0f
                        );
                        SSB::UI::Immediate::DragFloat(
                            "Restitution",
                            &entity->Physics.Restitution,
                            0.01f,
                            0.0f,
                            1.0f
                        );

                        SSB::UI::Immediate::Unindent();
                    }

                    SSB::UI::Immediate::Separator();
                    SSB::UI::Immediate::Text("Native C++ Script");
                    char scriptClass[128]{};
                    std::snprintf(scriptClass, sizeof(scriptClass), "%s", entity->ScriptClassName.c_str());
                    if (SSB::UI::Immediate::InputText("Registered Class", scriptClass, sizeof(scriptClass)))
                        entity->ScriptClassName = scriptClass;
                    SSB::UI::Immediate::TextDisabled("Runs when this class is registered with Engine::GetScriptSystem().");

                    SSB::UI::Immediate::Separator();
                    SSB::UI::Immediate::Text("Material");
                    SSB::UI::Immediate::Checkbox("Lit Preview", &m_MaterialPreviewLit);
                    if (!entity->Material.AlbedoTexturePath.empty())
                    {
                        const auto texture = TextureAssetCache::Load(entity->Material.AlbedoTexturePath);
                        if (texture)
                            SSB::UI::Immediate::Image(texture, {160.0f, 100.0f}, {0.0f, 1.0f}, {1.0f, 0.0f});
                        else
                            SSB::UI::Immediate::TextDisabled("Texture could not be loaded: %s",
                                std::filesystem::path(entity->Material.AlbedoTexturePath).filename().string().c_str());
                    }
                    const char* textureSlotLabel = entity->Material.AlbedoTexturePath.empty()
                        ? "Drop Albedo Texture Here" : "Replace Albedo Texture";
                    SSB::UI::Immediate::Button(textureSlotLabel);
                    std::filesystem::path droppedTexture;
                    if (AssetDragDrop::AcceptDrop(droppedTexture))
                    {
                        std::string extension = droppedTexture.extension().string();
                        std::transform(extension.begin(), extension.end(), extension.begin(),
                            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                        if (extension == ".png" || extension == ".jpg" || extension == ".jpeg" ||
                            extension == ".bmp" || extension == ".tga" || extension == ".webp")
                        {
                            entity->Material.AlbedoTexturePath = droppedTexture.string();
                            context.SetStatusMessage("Assigned albedo texture: " + droppedTexture.filename().string());
                        }
                        else
                            context.SetStatusMessage("Drop a PNG, JPG, BMP, TGA, or WebP texture here.");
                    }
                    SSB::UI::Immediate::SameLine();
                    SSB::UI::Immediate::BeginDisabled(entity->Material.AlbedoTexturePath.empty());
                    if (SSB::UI::Immediate::SmallButton("Clear Texture"))
                        entity->Material.AlbedoTexturePath.clear();
                    SSB::UI::Immediate::EndDisabled();
                    if (!entity->Material.AlbedoTexturePath.empty())
                        SSB::UI::Immediate::TextDisabled("%s", entity->Material.AlbedoTexturePath.c_str());
                    if (const std::uint32_t previewTexture = m_MaterialPreview.Render(
                        entity->Material, m_MaterialPreviewLit)) {
                        const float previewWidth = std::max(120.0f,
                            std::min(300.0f, SSB::UI::Immediate::GetContentRegionAvail().x));
                        SSB::UI::Immediate::Image(
                            static_cast<SSB::UI::Immediate::TextureId>(previewTexture),
                            {previewWidth, 174.0f}, {0.0f, 1.0f}, {1.0f, 0.0f});
                    } else {
                        SSB::UI::Immediate::TextDisabled("Material preview could not initialize.");
                    }
                    SSB::UI::Immediate::ColorEdit4("Base Color", entity->Material.BaseColor);
                    SSB::UI::Immediate::DragFloat("Ambient", &entity->Material.AmbientStrength, 0.01f, 0.0f, 2.0f);
                    SSB::UI::Immediate::DragFloat("Roughness", &entity->Material.Roughness, 0.01f, 0.02f, 1.0f);
                    SSB::UI::Immediate::DragFloat("Metallic", &entity->Material.Metallic, 0.01f, 0.0f, 1.0f);

                    SSB::UI::Immediate::Separator();
                    SSB::UI::Immediate::Text("Light");
                    SSB::UI::Immediate::Checkbox("Enable Light", &entity->Light.Enabled);
                    if (entity->Light.Enabled)
                    {
                        static constexpr const char* lightTypes[] = { "Directional", "Point", "Spot" };
                        int lightType = static_cast<int>(entity->Light.Type);
                        if (SSB::UI::Immediate::Combo("Light Type", &lightType, lightTypes, SSB_ARRAYSIZE(lightTypes)))
                            entity->Light.Type = static_cast<EditorLightType>(lightType);
                        SSB::UI::Immediate::ColorEdit3("Light Color", entity->Light.Color);
                        SSB::UI::Immediate::DragFloat("Intensity", &entity->Light.Intensity, 0.05f, 0.0f, 10000.0f);
                        if (entity->Light.Type != EditorLightType::Directional)
                            SSB::UI::Immediate::DragFloat("Range", &entity->Light.Range, 0.1f, 0.01f, 10000.0f);
                        if (entity->Light.Type == EditorLightType::Spot)
                        {
                            SSB::UI::Immediate::DragFloat("Inner Cone", &entity->Light.InnerConeDegrees, 0.5f, 0.0f, 89.0f);
                            SSB::UI::Immediate::DragFloat("Outer Cone", &entity->Light.OuterConeDegrees, 0.5f,
                                entity->Light.InnerConeDegrees, 89.9f);
                        }
                        SSB::UI::Immediate::BeginDisabled(entity->Light.Type != EditorLightType::Directional);
                        SSB::UI::Immediate::Checkbox("Cast Shadows", &entity->Light.CastShadows);
                        SSB::UI::Immediate::EndDisabled();
                    }

                    SSB::UI::Immediate::Separator();
                    SSB::UI::Immediate::Text("Gameplay");
                    SSB::UI::Immediate::Checkbox("Character Controller",
                        &entity->CharacterController.Enabled);
                    if (entity->CharacterController.Enabled)
                    {
                        SSB::UI::Immediate::Indent();
                        SSB::UI::Immediate::DragFloat("Move Speed",
                            &entity->CharacterController.MoveSpeed,
                            0.1f, 0.0f, 100.0f);
                        SSB::UI::Immediate::DragFloat("Jump Force",
                            &entity->CharacterController.JumpForce,
                            0.1f, 0.0f, 100.0f);
                        SSB::UI::Immediate::TextDisabled("Controls: W A S D and Space");
                        SSB::UI::Immediate::Unindent();
                    }

                    SSB::UI::Immediate::Separator();
                    SSB::UI::Immediate::Text("AI Agent");
                    SSB::UI::Immediate::Checkbox("Enable AI", &entity->AI.Enabled);
                    if (entity->AI.Enabled)
                    {
                        static constexpr const char* behaviorNames[] =
                        {
                            "Idle", "Patrol", "Seek Target", "Flee Target", "Wander", "Guard", "Navigate to Target"
                        };
                        int behavior = static_cast<int>(entity->AI.Behavior);
                        if (SSB::UI::Immediate::Combo("Behavior", &behavior,
                            behaviorNames, SSB_ARRAYSIZE(behaviorNames)))
                        {
                            entity->AI.Behavior =
                                static_cast<EditorAIBehavior>(behavior);
                        }

                        SSB::UI::Immediate::DragFloat("AI Move Speed", &entity->AI.MoveSpeed,
                            0.1f, 0.0f, 50.0f);
                        if (entity->AI.Behavior == EditorAIBehavior::Patrol)
                        {
                            SSB::UI::Immediate::DragFloat("Patrol Radius",
                                &entity->AI.PatrolRadius, 0.1f, 0.0f, 1000.0f);
                        }
                        else if (entity->AI.Behavior == EditorAIBehavior::SeekTarget ||
                            entity->AI.Behavior == EditorAIBehavior::FleeTarget ||
                            entity->AI.Behavior == EditorAIBehavior::NavigateToTarget)
                        {
                            const EditorEntity* target =
                                scene.GetEntity(entity->AI.TargetEntity);
                            const char* preview = target
                                ? target->Name.c_str() : "Select target";
                            if (SSB::UI::Immediate::BeginCombo("Target", preview))
                            {
                                if (SSB::UI::Immediate::Selectable("None",
                                    entity->AI.TargetEntity == 0))
                                    entity->AI.TargetEntity = 0;
                                for (EntityID targetID : scene.GetEntityOrder())
                                {
                                    if (targetID == entity->ID)
                                        continue;
                                    const EditorEntity* candidate =
                                        scene.GetEntity(targetID);
                                    if (!candidate)
                                        continue;
                                    const bool selected =
                                        entity->AI.TargetEntity == targetID;
                                    if (SSB::UI::Immediate::Selectable(candidate->Name.c_str(), selected))
                                        entity->AI.TargetEntity = targetID;
                                    if (selected)
                                        SSB::UI::Immediate::SetItemDefaultFocus();
                                }
                                SSB::UI::Immediate::EndCombo();
                            }
                            SSB::UI::Immediate::DragFloat("Stop Distance", &entity->AI.StopDistance, 0.05f, 0.0f, 100.0f);
                        }
                        if(entity->AI.Behavior==EditorAIBehavior::SeekTarget||entity->AI.Behavior==EditorAIBehavior::FleeTarget)
                            SSB::UI::Immediate::DragFloat("Sight Radius", &entity->AI.SightRadius, 0.1f, 0.0f, 10000.0f);
                        if(entity->AI.Behavior==EditorAIBehavior::NavigateToTarget)
                            SSB::UI::Immediate::TextDisabled("Uses the baked runtime navigation grid.");
                        if(entity->AI.Behavior==EditorAIBehavior::Wander)
                            SSB::UI::Immediate::DragFloat("Wander Radius", &entity->AI.WanderRadius, 0.1f, 0.0f, 1000.0f);
                        SSB::UI::Immediate::DragFloat("Acceleration", &entity->AI.Acceleration, 0.25f, 0.0f, 1000.0f);
                        SSB::UI::Immediate::TextDisabled("AI runs in the Runtime and moves its rigidbody.");
                    }

                    SSB::UI::Immediate::Separator();
                    SSB::UI::Immediate::Text("Camera");
                    SSB::UI::Immediate::Checkbox("Camera Component", &entity->Camera.Enabled);
                    if (entity->Camera.Enabled)
                    {
                        SSB::UI::Immediate::Checkbox("Primary Camera", &entity->Camera.Primary);
                        SSB::UI::Immediate::DragFloat("Field of View",
                            &entity->Camera.FieldOfViewDegrees, 0.5f, 1.0f, 120.0f);
                        SSB::UI::Immediate::DragFloat("Near Plane", &entity->Camera.NearPlane,
                            0.01f, 0.001f, 100.0f);
                        SSB::UI::Immediate::DragFloat("Far Plane", &entity->Camera.FarPlane,
                            1.0f, 1.0f, 100000.0f);
                    }

                    SSB::UI::Immediate::Separator();
                    SSB::UI::Immediate::Text("Animation");
                    SSB::UI::Immediate::Checkbox("Spin Animation", &entity->SpinAnimation.Enabled);
                    if (entity->SpinAnimation.Enabled)
                    {
                        SSB::UI::Immediate::DragFloat3("Rotation Speed (deg/s)",
                            entity->SpinAnimation.DegreesPerSecond, 1.0f,
                            -720.0f, 720.0f);
                    }

                    SSB::UI::Immediate::Separator();


                    SSB::UI::Immediate::TextDisabled(
                        "Entity ID: %llu",
                        static_cast<unsigned long long>(
                            entity->ID
                            )
                    );
                }
            }
        }

        SSB::UI::Immediate::End();
    }
}

