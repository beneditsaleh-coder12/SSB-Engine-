#include "EditorContext.h"
#include "../Project/ProjectManager.h"

#include <utility>
#include <algorithm>
#include <cmath>

namespace SSB::Editor
{
    EditorContext::EditorContext()
    {
        // Start with a real, visible cube instead of an empty entity named Cube.
        const EntityID cubeID = m_Scene.CreatePrimitive(EditorPrimitiveType::Cube);
        m_EntitySelection.Select(m_Scene, cubeID);
        m_SelectedPath = "Cube";
        m_ProjectManager=std::make_unique<ProjectManager>(*this);
    }

    EditorContext::~EditorContext() = default;

    ProjectManager& EditorContext::GetProjectManager() noexcept { return *m_ProjectManager; }
    const ProjectManager& EditorContext::GetProjectManager() const noexcept { return *m_ProjectManager; }

    void EditorContext::CreateDefaultScene()
    {
        m_Scene.Clear();
        m_EntitySelection.Clear();

        const EntityID groundID=m_Scene.CreatePrimitive(EditorPrimitiveType::Plane);
        if(auto* ground=m_Scene.GetEntity(groundID)) {
            ground->Name="Ground";ground->Transform.Position[1]=-0.1f;
            ground->Transform.Scale[0]=4.0f;ground->Transform.Scale[2]=4.0f;
            ground->Physics.RigidbodyEnabled=true;ground->Physics.RigidbodyType=EditorRigidbodyType::Static;
            ground->Physics.ColliderEnabled=true;ground->Physics.ColliderType=EditorColliderType::Plane3D;
            ground->Material.BaseColor[0]=0.30f;ground->Material.BaseColor[1]=0.34f;ground->Material.BaseColor[2]=0.37f;
        }

        const EntityID playerID=m_Scene.CreatePrimitive(EditorPrimitiveType::Cube);
        if(auto* player=m_Scene.GetEntity(playerID)) {
            player->Name="Player";player->Transform.Position[1]=0.65f;
            player->CharacterController.Enabled=true;
            player->Physics.RigidbodyEnabled=true;player->Physics.RigidbodyType=EditorRigidbodyType::Dynamic;
            player->Physics.ColliderEnabled=true;player->Physics.ColliderType=EditorColliderType::Capsule3D;
            player->Material.BaseColor[0]=0.18f;player->Material.BaseColor[1]=0.52f;player->Material.BaseColor[2]=0.95f;
            m_EntitySelection.Select(m_Scene,playerID);m_SelectedPath=player->Name;
        }

        const EntityID cameraID=m_Scene.CreateEntity("Game Camera");
        if(auto* camera=m_Scene.GetEntity(cameraID)) {
            camera->Camera.Enabled=true;camera->Camera.Primary=true;
            camera->Transform.Position[0]=0.0f;camera->Transform.Position[1]=3.2f;camera->Transform.Position[2]=8.0f;
            camera->Transform.Rotation[0]=-15.0f;
        }

        const EntityID sunID=m_Scene.CreateEntity("Sun");
        if(auto* sun=m_Scene.GetEntity(sunID)) {
            sun->Light.Enabled=true;sun->Light.Type=EditorLightType::Directional;
            sun->Light.Intensity=2.2f;sun->Light.CastShadows=true;
            sun->Transform.Rotation[0]=50.0f;sun->Transform.Rotation[1]=-30.0f;
        }
        const EntityID modelID=m_Scene.CreateEntity("Starter Crate");
        if(auto* model=m_Scene.GetEntity(modelID)) {
            model->Transform.Position[0]=2.0f;model->Transform.Position[1]=0.5f;
            model->Transform.Scale[0]=model->Transform.Scale[1]=model->Transform.Scale[2]=0.75f;
            model->ModelAssetPath=(m_ProjectRoot/"Assets"/"Models"/"StarterCrate.obj").string();
        }
        m_Scene.SetName("Main Scene");
        m_ActiveScenePath = m_ProjectRoot.empty()
            ? std::filesystem::path{}
            : m_ProjectRoot / "Scenes" / "Main.ssbscene";
        m_StatusMessage="Default game scene created with ground, player, camera, and sun.";
    }

    void EditorContext::SetProjectRoot(std::filesystem::path path)
    {
        m_ProjectRoot = std::move(path);
    }

    const std::filesystem::path&
        EditorContext::GetProjectRoot() const noexcept
    {
        return m_ProjectRoot;
    }

    void EditorContext::SetActiveScenePath(std::filesystem::path path)
    {
        m_ActiveScenePath = std::move(path);
    }

    const std::filesystem::path& EditorContext::GetActiveScenePath() const noexcept
    {
        return m_ActiveScenePath;
    }

    void

        EditorContext::SetSelectedPath(std::filesystem::path path)
    {
        m_SelectedPath = std::move(path);
    }

    const std::filesystem::path&
        EditorContext::GetSelectedPath() const noexcept
    {
        return m_SelectedPath;
    }

    void EditorContext::ClearSelection()
    {
        m_SelectedPath.clear();
        m_EntitySelection.Clear();
    }

    void EditorContext::AddLog(
        EditorLogLevel level,

        std::string message)
    {
        m_Logs.push_back({ level, std::move(message) });
    }

    const std::vector<EditorLogEntry>&
        EditorContext::GetLogs() const noexcept
    {
        return m_Logs;
    }

    void EditorContext::ClearLogs()
    {
        m_Logs.clear();
    }

    void EditorContext::SetPlayState(EditorPlayState state) noexcept

    {
        m_PlayState = state;
        if (m_Runtime && m_Runtime->GetAudioSystem().IsInitialized())
        {
            if (state == EditorPlayState::Paused)
                m_Runtime->GetAudioSystem().Pause();
            else if (state == EditorPlayState::Playing)
                m_Runtime->GetAudioSystem().Resume();
        }
    }

    EditorPlayState EditorContext::GetPlayState() const noexcept
    {
        return m_PlayState;
    }

    bool EditorContext::IsPlaying() const noexcept
    {
        return m_PlayState == EditorPlayState::Playing;
    }

    void EditorContext::SetStatusMessage(std::string message)

    {
        m_StatusMessage = std::move(message);
    }

    std::string_view
        EditorContext::GetStatusMessage() const noexcept
    {
        return m_StatusMessage;
    }

    EditorServiceRegistry&
        EditorContext::GetServiceRegistry() noexcept
    {
        return m_ServiceRegistry;
    }

    EditorNotificationService&


        EditorContext::GetNotificationService() noexcept
    {
        return m_NotificationService;
    }

    EditorDebugSettings&
        EditorContext::GetDebugSettings() noexcept
    {
        return m_DebugSettings;
    }

    const EditorDebugSettings&
        EditorContext::GetDebugSettings() const noexcept
    {
        return m_DebugSettings;
    }

    EditorDebugStats&

        EditorContext::GetDebugStats() noexcept
    {
        return m_DebugStats;
    }

    const EditorDebugStats&
        EditorContext::GetDebugStats() const noexcept
    {
        return m_DebugStats;
    }

    EditorScene& EditorContext::GetScene() noexcept
    {
        return m_Scene;
    }

    const EditorScene& EditorContext::GetScene() const noexcept

    {
        return m_Scene;
    }

    EntitySelection& EditorContext::GetEntitySelection() noexcept
    {
        return m_EntitySelection;
    }

    const EntitySelection&
        EditorContext::GetEntitySelection() const noexcept
    {
        return m_EntitySelection;
    }

    bool EditorContext::StartRuntime()
    {

        if (m_Runtime && m_Runtime->IsInitialized())
            return true;

        Engine::Config config{};
        config.Title = "SSB Game";
        config.Width = 1280;
        config.Height = 720;

        m_Runtime = std::make_unique<Engine>(config);

        if (!m_Runtime->InitializeEmbedded())
        {
            m_Runtime.reset();

            SetPlayState(EditorPlayState::Edit);
            SetStatusMessage("Failed to initialize SSB Runtime.");

            AddLog(

                EditorLogLevel::Error,
                "Failed to initialize embedded SSB Runtime."
            );

            return false;
        }

        if (!SynchronizeRuntimeScene())
        {
            m_Runtime->ShutDown();
            m_Runtime.reset();
            return false;
        }

        if (!SynchronizeRuntimePhysics())
        {
            m_Runtime->ShutDown();
            m_Runtime.reset();
            SetPlayState(EditorPlayState::Edit);
            SetStatusMessage("Failed to apply scene physics settings.");
            AddLog(EditorLogLevel::Error,
                "Failed to apply scene physics settings to Runtime.");
            return false;
        }

        m_Runtime->GetAISystem().GetNavigationSystem().Bake(m_Runtime->GetScene());


        SetPlayState(EditorPlayState::Playing);
        SetStatusMessage("SSB Runtime started.");

        AddLog(
            EditorLogLevel::Info,
            "SSB Runtime started in embedded mode."
        );

        return true;
    }

    void EditorContext::StopRuntime()
    {
        if (m_Runtime)
        {
            m_Runtime->ShutDown();
            m_Runtime.reset();
        }

        SetPlayState(EditorPlayState::Edit);
        SetStatusMessage("SSB Runtime stopped.");

        AddLog(EditorLogLevel::Info,"SSB Runtime stopped.");
    }

    void EditorContext::TickRuntime(float deltaTime)
    {

        if (m_Runtime && m_Runtime->IsRunning())
        {
            SynchronizeRuntimePhysics();
            if (m_PlayState == EditorPlayState::Playing)
                m_Runtime->Tick(deltaTime);
        }
    }

    Engine* EditorContext::GetRuntime() noexcept
    {
        return m_Runtime.get();
    }

    const Engine* EditorContext::GetRuntime() const noexcept
    {
        return m_Runtime.get();
    }

    bool EditorContext::SynchronizeRuntimeScene()
    {
        if (!m_Runtime)
            return false;

        const bool success = SynchronizeEditorScene(
            m_Scene,
            m_Runtime->GetScene(),
            m_RuntimeEntityIDs
        );

        if (!success)
        {
            AddLog(
                EditorLogLevel::Error,
                "Failed to synchronize Editor Scene with Runtime Scene."
            );

            return false;
        }

        m_Runtime->GetLightingSystem().Update(m_Runtime->GetScene());

        AddLog(
            EditorLogLevel::Info,
            "Editor Scene synchronized with Runtime."
        );

        return true;
    }

    bool EditorContext::SynchronizeRuntimePhysics()
    {
        if (!m_Runtime)
            return false;

        const EditorPhysicsWorldSettings& settings =
            m_Scene.GetPhysicsWorldSettings();
        auto& world = m_Runtime->GetPhysicsWorld();
        m_Runtime->GetLightingSystem().SetShadowsEnabled(m_Scene.GetShadowsEnabled());
        world.SetGravity({ settings.Gravity[0], settings.Gravity[1], settings.Gravity[2] });
        world.SetFixedTimeStep(settings.FixedTimeStep);
        world.SetMaxSubSteps(static_cast<unsigned int>(
            std::clamp(settings.MaxSubSteps, 1, 32)));

        for (EntityID editorID : m_Scene.GetEntityOrder())
        {
            EditorEntity* entity = m_Scene.GetEntity(editorID);
            const auto runtimeID = m_RuntimeEntityIDs.find(editorID);
            if (!entity || runtimeID == m_RuntimeEntityIDs.end())
                continue;

            if (SSB::SceneEntity* runtimeEntity =
                m_Runtime->GetScene().GetEntity(runtimeID->second))
            {
                runtimeEntity->Camera.Enabled = entity->Camera.Enabled;
                runtimeEntity->ModelAssetPath = entity->ModelAssetPath;
                runtimeEntity->ScriptClassName = entity->ScriptClassName;
                runtimeEntity->Camera.Primary = entity->Camera.Primary;
                runtimeEntity->Camera.FieldOfViewDegrees = entity->Camera.FieldOfViewDegrees;
                runtimeEntity->Camera.NearPlane = entity->Camera.NearPlane;
                runtimeEntity->Camera.FarPlane = entity->Camera.FarPlane;
                std::copy(std::begin(entity->Material.BaseColor), std::end(entity->Material.BaseColor), std::begin(runtimeEntity->Material.BaseColor));
                runtimeEntity->Material.AmbientStrength = entity->Material.AmbientStrength;
                runtimeEntity->Material.Roughness = entity->Material.Roughness;
                runtimeEntity->Material.Metallic = entity->Material.Metallic;
                runtimeEntity->Material.AlbedoTexturePath = entity->Material.AlbedoTexturePath;
                runtimeEntity->Light.Enabled = entity->Light.Enabled;
                runtimeEntity->Light.Type = static_cast<SSB::SceneLightType>(entity->Light.Type);
                std::copy(std::begin(entity->Light.Color), std::end(entity->Light.Color), std::begin(runtimeEntity->Light.Color));
                runtimeEntity->Light.Intensity = entity->Light.Intensity;
                runtimeEntity->Light.Range = entity->Light.Range;
                runtimeEntity->Light.InnerConeDegrees = entity->Light.InnerConeDegrees;
                runtimeEntity->Light.OuterConeDegrees = entity->Light.OuterConeDegrees;
                runtimeEntity->Light.CastShadows = entity->Light.CastShadows;
            }

            SSB::Animation::MotionSettings animation{};
            animation.RotationDegreesPerSecond = { entity->SpinAnimation.DegreesPerSecond[0],
                entity->SpinAnimation.DegreesPerSecond[1], entity->SpinAnimation.DegreesPerSecond[2] };
            animation.PositionAmplitude = { entity->SpinAnimation.PositionAmplitude[0],
                entity->SpinAnimation.PositionAmplitude[1], entity->SpinAnimation.PositionAmplitude[2] };
            animation.ScaleAmplitude = { entity->SpinAnimation.ScaleAmplitude[0],
                entity->SpinAnimation.ScaleAmplitude[1], entity->SpinAnimation.ScaleAmplitude[2] };
            animation.FrequencyHz = entity->SpinAnimation.FrequencyHz;
            animation.PlaybackSpeed = entity->SpinAnimation.PlaybackSpeed;
            animation.Paused = entity->SpinAnimation.Paused;
            m_Runtime->ConfigureAnimation(runtimeID->second, entity->SpinAnimation.Enabled, animation);

            SSB::Animation::AnimationClip clip{};
            clip.Name=entity->AnimationClipName;
            clip.Loop=entity->AnimationClipLoop;
            clip.Playing=entity->AnimationClipPlaying;
            clip.PlaybackSpeed=entity->SpinAnimation.PlaybackSpeed;
            clip.Keys.reserve(entity->AnimationKeys.size());
            for(const auto& key:entity->AnimationKeys)
                clip.Keys.push_back({key.Time,{key.Position[0],key.Position[1],key.Position[2]},
                    {key.RotationDegrees[0],key.RotationDegrees[1],key.RotationDegrees[2]},
                    {key.Scale[0],key.Scale[1],key.Scale[2]}});
            if(entity->AnimationRequestCrossFade) {
                if(auto* runtimeAnimated=m_Runtime->GetScene().GetEntity(runtimeID->second))
                    m_Runtime->GetAnimationSystem().CrossFadeClip(runtimeID->second,clip,
                        runtimeAnimated->TransformData,entity->AnimationCrossFadeSeconds);
                entity->AnimationRequestCrossFade=false;
            } else m_Runtime->GetAnimationSystem().SetClip(runtimeID->second,clip);

            const auto& physics = entity->Physics;
            const bool hasController = entity->CharacterController.Enabled;
            const bool hasAI = entity->AI.Enabled;
            const bool needsBody = physics.RigidbodyEnabled ||
                physics.ColliderEnabled || hasController || hasAI;
            if (!needsBody)
            {
                m_Runtime->ConfigureCharacterController(runtimeID->second,
                    false, 0.0f, 0.0f);
                SSB::AI::AgentConfig disabledAgent{};
                disabledAgent.Entity = runtimeID->second;
                m_Runtime->ConfigureAIAgent(disabledAgent, false);
                m_Runtime->RemoveCollider(runtimeID->second);
                m_Runtime->RemoveRigidbody(runtimeID->second);
                continue;
            }

            SSB::Physics::RigidbodyType bodyType = SSB::Physics::RigidbodyType::Static;
            if (hasController || hasAI)
                bodyType = SSB::Physics::RigidbodyType::Dynamic;
            else if (physics.RigidbodyEnabled)
            {
                switch (physics.RigidbodyType)
                {
                case EditorRigidbodyType::Dynamic:
                    bodyType = SSB::Physics::RigidbodyType::Dynamic;
                    break;
                case EditorRigidbodyType::Kinematic:
                    bodyType = SSB::Physics::RigidbodyType::Kinematic;
                    break;
                default:
                    bodyType = SSB::Physics::RigidbodyType::Static;
                    break;
                }
            }

            auto* body = m_Runtime->CreateRigidbody(
                runtimeID->second, bodyType, physics.Mass);
            if (!body)
                return false;
            body->SetGravityScale(physics.GravityScale);
            body->SetLinearDamping(physics.LinearDamping);
            m_Runtime->ConfigureCharacterController(runtimeID->second,
                hasController && !hasAI, entity->CharacterController.MoveSpeed,
                entity->CharacterController.JumpForce);

            SSB::AI::AgentConfig aiConfig{};
            aiConfig.Entity = runtimeID->second;
            aiConfig.Mode = static_cast<SSB::AI::Behavior>(entity->AI.Behavior);
            aiConfig.MoveSpeed = entity->AI.MoveSpeed;
            aiConfig.PatrolRadius = entity->AI.PatrolRadius;
            aiConfig.StopDistance = entity->AI.StopDistance;
            aiConfig.SightRadius = entity->AI.SightRadius;
            aiConfig.Acceleration = entity->AI.Acceleration;
            aiConfig.WanderRadius = entity->AI.WanderRadius;
            if (const auto target = m_RuntimeEntityIDs.find(entity->AI.TargetEntity);
                target != m_RuntimeEntityIDs.end())
                aiConfig.Target = target->second;
            m_Runtime->ConfigureAIAgent(aiConfig, hasAI);

            const bool needsCollider = physics.ColliderEnabled || hasController || hasAI;
            if (!needsCollider)
            {
                m_Runtime->RemoveCollider(runtimeID->second);
                continue;
            }

            const float hx = std::max(std::abs(entity->Transform.Scale[0]) * 0.5f, 0.001f);
            const float hy = std::max(std::abs(entity->Transform.Scale[1]) * 0.5f, 0.001f);
            const float hz = std::max(std::abs(entity->Transform.Scale[2]) * 0.5f, 0.001f);
            SSB::Physics::ColliderShape shape =
                (hasController || hasAI) && !physics.ColliderEnabled
                ? SSB::Physics::ColliderShape{ SSB::Physics::SphereShape(std::max({ hx, hy, hz })) }
                : SSB::Physics::ColliderShape{ SSB::Physics::BoxShape({ hx, hy, hz }) };

            if (physics.ColliderEnabled) switch (physics.ColliderType)
            {
            case EditorColliderType::Sphere3D:
                shape = SSB::Physics::SphereShape(std::max({ hx, hy, hz }));
                break;
            case EditorColliderType::Capsule3D:
                shape = SSB::Physics::SphereShape(std::max(hx, hz));
                break;
            case EditorColliderType::Cylinder3D:
                shape = SSB::Physics::BoxShape({ hx, hy, hz });
                break;
            case EditorColliderType::Plane3D:
                // PrimitiveMesh::CreatePlane is ten units wide before scaling.
                // Match its real footprint so the starter player cannot fall
                // through the small collider that used to sit under a huge plane.
                shape = SSB::Physics::BoxShape({ hx * 10.0f, 0.01f, hz * 10.0f });
                break;
            case EditorColliderType::ConvexMesh3D:
            case EditorColliderType::TriangleMesh3D:
                shape = SSB::Physics::BoxShape({ hx, 0.01f, hz });
                break;
            case EditorColliderType::Box2D:
            case EditorColliderType::Capsule2D:
            case EditorColliderType::Polygon2D:
                shape = SSB::Physics::BoxShape2D({ hx * 2.0f, hy * 2.0f });
                break;
            case EditorColliderType::Circle2D:
                shape = SSB::Physics::CircleShape2D(std::max(hx, hy));
                break;
            default:
                break;
            }

            SSB::Physics::PhysicsMaterial material;
            material.SetFriction(physics.StaticFriction, physics.DynamicFriction);
            material.SetRestitution(physics.Restitution);
            if (!m_Runtime->CreateCollider(runtimeID->second, std::move(shape),
                material, physics.IsTrigger))
            {
                return false;
            }
        }
        m_Runtime->GetLightingSystem().Update(m_Runtime->GetScene());
        return true;
    }


}

