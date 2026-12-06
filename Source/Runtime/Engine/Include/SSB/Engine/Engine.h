#pragma once

#include "EngineAPI.h"
#include <SSB/Core/CoreRuntime.h>
#include <SSB/Platform/PlatformSystem.h>
#include <SSB/Lighting/LightingSystem.h>
#include <SSB/Scripting/ScriptSystem.h>

#include "../../../../Window/Include/SSB/Window/Window.h"
#include "../../../../Input/Include/SSB/Input/Input.h"
#include "../../../../Input/Include/SSB/Input/InputActionMap.h"
#include "../../../../Input/Include/SSB/Input/VirtualJoystick.h"
#include "../../../../Input/Include/SSB/Input/VirtualButton.h"
#include "../../../../Events/Include/SSB/Events/EventManager.h"
#include "../../../../Events/Include/SSB/Events/EventBus.h"
#include "../../../../Time/Include/SSB/Time/FrameTimer.h"
#include "../../../../Scene/Include/SSB/Scene/Scene.h"
#include "../../../../Assets/Include/SSB/Assets/AssetManager.h"
#include "../../../../Physics/Include/SSB/Physics/World/PhysicsWorld.h"
#include "../../../../Physics/Include/SSB/Physics/Collision/Collider.h"
#include "../../../../Physics/Include/SSB/Physics/Collision/CollisionDetection.h"
#include "../../../../AI/Include/SSB/AI/AISystem.h"
#include "../../../../Animation/Include/SSB/Animation/AnimationSystem.h"
#include "../../../../Renderer/Include/SSB/Renderer/Renderer.h"

#include "../../../../Jobs/Include/SSB/Jobs/JobSystem.h"
#include "../../../../Audio/Include/SSB/Audio/AudioSystem.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <functional>

class SSB_ENGINE_API Engine
{
public:
    struct PhysicsContact
    {
        SSB::EntityID EntityA{};
        SSB::EntityID EntityB{};
        SSB::Physics::Vector3 Point{};
        SSB::Physics::Vector3 Normal{};
        float Penetration{};
        bool IsTrigger{};
    };
    using PhysicsContactCallback = std::function<void(const PhysicsContact&)>;

    struct Config
    {
        std::string Title{ "SSB Engine" };
        int Width{ 1280 };
        int Height{ 720 };
        float MaxDeltaTime{ 0.25f };
        bool EnableAudio{ false };
    };

public:
    Engine();
    explicit Engine(const Config& config);
    ~Engine();

    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    Engine(Engine&&) = delete;
    Engine& operator=(Engine&&) = delete;

    bool Initialize();
    bool InitializeEmbedded();

    void Run();
    void Tick(float deltaTime);
    void BeginInputFrame() noexcept;
    void HandleEvent(const SDL_Event& event);
    void ShutDown();

    void RequestQuit() noexcept;

    [[nodiscard]] bool IsRunning() const noexcept;
    [[nodiscard]] bool IsInitialized() const noexcept;

    [[nodiscard]] const Config& GetConfig() const noexcept;

    [[nodiscard]] Window& GetWindow() noexcept;
    [[nodiscard]] Input& GetInput() noexcept;
    [[nodiscard]] SSB::Input::InputActionMap& GetInputActionMap() noexcept;
    [[nodiscard]] SSB::Input::VirtualJoystick& GetMovementJoystick() noexcept;
    [[nodiscard]] SSB::Input::VirtualButton& GetJumpButton() noexcept;
    [[nodiscard]] SSB::Events::EventManager& GetEventManager() noexcept;
    [[nodiscard]] SSB::Events::EventBus& GetEventBus() noexcept;

    [[nodiscard]] SSB::FrameTimer& GetTimer() noexcept;
    [[nodiscard]] SSB::Scene& GetScene() noexcept;
    [[nodiscard]] SSB::AssetManager& GetAssetManager() noexcept;

    [[nodiscard]] SSB::Physics::PhysicsWorld& GetPhysicsWorld() noexcept;

    [[nodiscard]]
    SSB::Physics::Rigidbody* CreateRigidbody(
        SSB::EntityID entityID,
        SSB::Physics::RigidbodyType type =
        SSB::Physics::RigidbodyType::Dynamic,
        float mass = 1.0f
    );

    bool RemoveRigidbody(SSB::EntityID entityID);

    [[nodiscard]] SSB::Physics::Collider* CreateCollider(
        SSB::EntityID entityID,
        SSB::Physics::ColliderShape shape,
        const SSB::Physics::PhysicsMaterial& material = {},
        bool isTrigger = false);
    bool RemoveCollider(SSB::EntityID entityID);
    [[nodiscard]] SSB::Physics::Collider* GetCollider(SSB::EntityID entityID) noexcept;
    [[nodiscard]] const std::vector<PhysicsContact>& GetPhysicsContacts() const noexcept;
    void SetPhysicsContactCallback(PhysicsContactCallback callback);
    void ConfigureCharacterController(
        SSB::EntityID entityID, bool enabled, float moveSpeed, float jumpForce);
    void ConfigureAIAgent(const SSB::AI::AgentConfig& config, bool enabled);
    void ConfigureSpinAnimation(SSB::EntityID entityID, bool enabled,
        const SSB::Vector3& degreesPerSecond);
    void ConfigureAnimation(SSB::EntityID entityID, bool enabled,
        const SSB::Animation::MotionSettings& settings);

    [[nodiscard]] SSB::Renderer::Renderer& GetRenderer() noexcept;
    [[nodiscard]] SSB::JobSystem& GetJobSystem() noexcept;
    [[nodiscard]] SSB::AI::AISystem& GetAISystem() noexcept;
    [[nodiscard]] SSB::Animation::AnimationSystem& GetAnimationSystem() noexcept;

    [[nodiscard]] SSB::AudioSystem& GetAudioSystem() noexcept;
    [[nodiscard]] SSB::Core::CoreRuntime& GetCoreRuntime() noexcept;
    [[nodiscard]] SSB::Platform::PlatformSystem& GetPlatformSystem() noexcept;
    [[nodiscard]] SSB::Lighting::LightingSystem& GetLightingSystem() noexcept;
    [[nodiscard]] SSB::Scripting::ScriptSystem& GetScriptSystem() noexcept;

private:
    void ProcessEvents();
    void Update(float deltaTime);
    void DetectAndResolveCollisions();
    void UpdateCharacterControllers();
    void ShutdownSystems() noexcept;
    void RegisterRuntimeServices();

private:
    Config m_config{};

    Window m_window{};
    Input m_input{};
    SSB::Input::InputActionMap m_actionMap{};
    SSB::Input::VirtualJoystick m_movementJoystick{{0.0f,0.65f,0.32f,0.35f}};
    SSB::Input::VirtualButton m_jumpButton{{0.80f,0.70f,0.20f,0.30f}};
    SSB::Events::EventManager m_eventManager{};
    SSB::Events::EventBus m_eventBus{};
    SSB::FrameTimer m_timer{};
    SSB::Scene m_scene{};
    SSB::AssetManager m_assetManager{};
    SSB::Core::CoreRuntime m_coreRuntime{};
    SSB::Platform::PlatformSystem m_platformSystem{};
    SSB::Lighting::LightingSystem m_lightingSystem{};

    SSB::Physics::PhysicsWorld m_physicsWorld{};


    // Engine possède les Rigidbody.
    // PhysicsWorld conserve uniquement leurs pointeurs.
    std::unordered_map<
        SSB::EntityID,
        std::unique_ptr<SSB::Physics::Rigidbody>
    > m_rigidbodies{};

    std::unordered_map<
        SSB::EntityID,
        std::unique_ptr<SSB::Physics::Collider>
    > m_colliders{};
    std::vector<PhysicsContact> m_physicsContacts{};
    PhysicsContactCallback m_physicsContactCallback{};
    struct CharacterControllerState
    {
        float MoveSpeed{ 5.0f };
        float JumpForce{ 5.0f };
        bool Grounded{ false };
    };
    std::unordered_map<SSB::EntityID, CharacterControllerState> m_characterControllers{};

    SSB::Renderer::Renderer m_renderer{};
    SSB::JobSystem m_jobSystem{};
    SSB::AudioSystem m_audioSystem{};
    SSB::AI::AISystem m_aiSystem{};
    SSB::Animation::AnimationSystem m_animationSystem{};
    SSB::Scripting::ScriptSystem m_scriptSystem{};

    bool m_isInitialized{ false };
    bool m_isRunning{ false };
    bool m_sdlInitialized{ false };
    bool m_isEmbedded{ false };
};




