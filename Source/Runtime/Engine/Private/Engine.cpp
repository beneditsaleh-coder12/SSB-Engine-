#include <SSB/Engine/Engine.h>

#include "../../Logger/Include/SSB/Logger/Logger.h"
#include "../../Memory/Include/SSB/Memory/Memory.h"
#include "../../Math/Include/SSB/Math/Transform.h"
#include "../../Physics/Include/SSB/Physics/Collision/CollisionSolver.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <string_view>
#include <utility>

Engine::Engine() = default;

Engine::Engine(const Config& config)
    : m_config{ config }
{
}

Engine::~Engine()
{
    ShutDown();
}

bool Engine::Initialize()
{

    if (m_isInitialized || m_sdlInitialized)
        return false;

    if (m_config.Width <= 0 || m_config.Height <= 0)
        return false;

    if (!std::isfinite(m_config.MaxDeltaTime) ||
        m_config.MaxDeltaTime <= 0.0f)
    {
        return false;
    }

    SDL_InitFlags initFlags = SDL_INIT_VIDEO | SDL_INIT_EVENTS;
    if (m_config.EnableAudio)
        initFlags |= SDL_INIT_AUDIO;

    if (!SDL_Init(initFlags))
    {
        std::string_view message =
            "SSB Engine: SDL initialization failed.";

        SSB::Logger::Error(message);
        return false;
    }

    m_sdlInitialized = true;

    if (!m_platformSystem.Initialize(m_config.Title))
        SSB::Logger::Warning("SSB Engine: platform services could not resolve all user paths.");

    if (!m_window.Create(
        m_config.Title.c_str(),
        m_config.Width,
        m_config.Height))
    {
        std::string_view message =
            "SSB Engine: window creation failed.";

        SSB::Logger::Error(message);
        ShutdownSystems();
        return false;
    }

    if (!m_input.Initialize())

    {
        std::string_view message =
            "SSB Engine: input initialization failed.";

        SSB::Logger::Error(message);
        ShutdownSystems();
        return false;
    }

    m_actionMap.BindKey("MoveForward",Key::W);m_actionMap.BindKey("MoveBack",Key::S);
    m_actionMap.BindKey("MoveLeft",Key::A);m_actionMap.BindKey("MoveRight",Key::D);
    m_actionMap.BindKey("Jump",Key::Space);

    m_timer.Reset();

    m_coreRuntime.Initialize();
    RegisterRuntimeServices();

    m_isEmbedded = false;
    m_isInitialized = true;
    m_isRunning = true;

    SSB::Logger::Info(
        "SSB Engine initialized successfully."
    );

    return true;

}

bool Engine::InitializeEmbedded()
{
    if (m_isInitialized || m_sdlInitialized)
        return false;

    if (!std::isfinite(m_config.MaxDeltaTime) ||
        m_config.MaxDeltaTime <= 0.0f)
    {
        return false;
    }

    // SDL est déjà initialisé par SSB Editor.
    // Le Runtime ne crée pas de fenêtre supplémentaire.

    if (!m_input.Initialize())
    {
        SSB::Logger::Error("SSB Engine: embedded input initialization failed.");

        return false;
    }

    m_actionMap.BindKey("MoveForward",Key::W);m_actionMap.BindKey("MoveBack",Key::S);
    m_actionMap.BindKey("MoveLeft",Key::A);m_actionMap.BindKey("MoveRight",Key::D);
    m_actionMap.BindKey("Jump",Key::Space);

    if (!m_platformSystem.Initialize(m_config.Title))
        SSB::Logger::Warning("SSB Engine: platform services could not resolve all user paths.");

    m_timer.Reset();

    m_coreRuntime.Initialize();
    RegisterRuntimeServices();

    m_isEmbedded = true;
    m_isInitialized = true;
    m_isRunning = true;

    SSB::Logger::Info("SSB Engine embedded mode initialized.");

    return true;
}

void Engine::Run()
{
    if (!m_isInitialized || !m_isRunning || m_isEmbedded)
        return;

    while (m_isRunning)
    {
        const SSB::TimeStep timeStep = m_timer.Tick();

        Tick(timeStep.GetSecondsFloat());

        if (m_isRunning)
        {
            m_renderer.clear(0.10f, 0.105f, 0.12f);
            m_window.SwapBuffers();
        }

        SDL_Delay(1);
    }

    ShutDown();
}

void Engine::Tick(float deltaTime)
{

    if (!m_isInitialized || !m_isRunning)
        return;

    if (!std::isfinite(deltaTime) || deltaTime < 0.0f)
        deltaTime = 0.0f;

    deltaTime = std::min(
        deltaTime,
        m_config.MaxDeltaTime
    );

    // In embedded mode the host owns event polling and calls
    // BeginInputFrame before forwarding its events.
    if (!m_isEmbedded)
    {
        BeginInputFrame();
        ProcessEvents();
    }

    if (m_eventManager.IsQuitRequested())
    {
        RequestQuit();
        return;
    }

    m_coreRuntime.BeginFrame(deltaTime);
    Update(deltaTime);
    m_lightingSystem.Update(m_scene);
}

void Engine::BeginInputFrame() noexcept
{
    m_input.Update();
}

void Engine::HandleEvent(const SDL_Event& event)
{
    m_eventManager.ProcessEvent(event);
    m_input.ProcessEvent(event);
    SSB::Events::EventView eventView{event.type,&event,false};
    m_eventBus.Publish(eventView);

    if (event.type == SDL_EVENT_QUIT ||
        (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED &&
         m_window.GetNativeWindow() &&
         event.window.windowID == SDL_GetWindowID(m_window.GetNativeWindow())))
    {
        RequestQuit();
    }
}

void Engine::ProcessEvents()
{
    SDL_Event event{};

    while (SDL_PollEvent(&event))
    {
        HandleEvent(event);
        if (!m_isRunning)
            break;
    }
}

SSB::Physics::Rigidbody* Engine::CreateRigidbody(
    SSB::EntityID entityID,
    SSB::Physics::RigidbodyType type,
    float mass
)
{
    SSB::SceneEntity* entity = m_scene.GetEntity(entityID);


    if (!entity)
        return nullptr;

    const auto existing = m_rigidbodies.find(entityID);

    if (existing != m_rigidbodies.end())
    {
        existing->second->SetType(type);
        existing->second->SetMass(mass);
        return existing->second.get();
    }

    auto body =
        std::make_unique<SSB::Physics::Rigidbody>(type);

    body->SetMass(mass);

    body->SetPosition({
        entity->TransformData.Position.X,
        entity->TransformData.Position.Y,
        entity->TransformData.Position.Z

        });

    SSB::Physics::Rigidbody* result = body.get();

    m_physicsWorld.AddBody(*result);

    m_rigidbodies.emplace(
        entityID,
        std::move(body)
    );

    return result;
}

SSB::Physics::Collider* Engine::CreateCollider(
    SSB::EntityID entityID,
    SSB::Physics::ColliderShape shape,
    const SSB::Physics::PhysicsMaterial& material,
    bool isTrigger)
{
    if (!m_scene.GetEntity(entityID))
        return nullptr;

    auto body = m_rigidbodies.find(entityID);
    if (body == m_rigidbodies.end())
    {
        if (!CreateRigidbody(
            entityID,
            SSB::Physics::RigidbodyType::Static,
            1.0f))
        {
            return nullptr;
        }
        body = m_rigidbodies.find(entityID);
    }

    auto& collider = m_colliders[entityID];
    if (!collider)
        collider = std::make_unique<SSB::Physics::Collider>(*body->second);

    collider->SetShape(std::move(shape));
    collider->SetMaterial(material);
    collider->SetTrigger(isTrigger);
    collider->SetEnabled(true);
    return collider.get();
}

bool Engine::RemoveCollider(SSB::EntityID entityID)
{
    return m_colliders.erase(entityID) != 0;
}

SSB::Physics::Collider* Engine::GetCollider(SSB::EntityID entityID) noexcept
{
    const auto iterator = m_colliders.find(entityID);
    return iterator == m_colliders.end() ? nullptr : iterator->second.get();
}

const std::vector<Engine::PhysicsContact>& Engine::GetPhysicsContacts() const noexcept
{
    return m_physicsContacts;
}

void Engine::SetPhysicsContactCallback(PhysicsContactCallback callback)
{
    m_physicsContactCallback = std::move(callback);
}

void Engine::ConfigureCharacterController(
    SSB::EntityID entityID,
    bool enabled,
    float moveSpeed,
    float jumpForce)
{
    if (!enabled)
    {
        m_characterControllers.erase(entityID);
        return;
    }

    auto& controller = m_characterControllers[entityID];
    controller.MoveSpeed = std::isfinite(moveSpeed)
        ? std::max(moveSpeed, 0.0f) : 5.0f;
    controller.JumpForce = std::isfinite(jumpForce)
        ? std::max(jumpForce, 0.0f) : 5.0f;
}

void Engine::ConfigureAIAgent(const SSB::AI::AgentConfig& config, bool enabled)
{
    if (!enabled)
    {
        m_aiSystem.RemoveAgent(config.Entity);
        return;
    }

    const SSB::SceneEntity* entity = m_scene.GetEntity(config.Entity);
    if (!entity)
        return;

    const SSB::Physics::Vector3 spawnPosition{
        entity->TransformData.Position.X,
        entity->TransformData.Position.Y,
        entity->TransformData.Position.Z
    };
    m_aiSystem.Configure(config, spawnPosition);
}

void Engine::ConfigureSpinAnimation(SSB::EntityID entityID, bool enabled,
    const SSB::Vector3& degreesPerSecond)
{
    m_animationSystem.SetSpin(entityID, enabled, degreesPerSecond);
}

void Engine::ConfigureAnimation(SSB::EntityID entityID, bool enabled,
    const SSB::Animation::MotionSettings& settings)
{
    if (SSB::SceneEntity* entity = m_scene.GetEntity(entityID))
        m_animationSystem.SetMotion(entityID, enabled, settings, entity->TransformData);
}

bool Engine::RemoveRigidbody(SSB::EntityID entityID)
{
    const auto iterator = m_rigidbodies.find(entityID);


    if (iterator == m_rigidbodies.end())
        return false;

    RemoveCollider(entityID);

    m_physicsWorld.RemoveBody(*iterator->second);

    m_rigidbodies.erase(iterator);

    return true;
}

void Engine::Update(float deltaTime)
{
    if (!m_isRunning)
        return;

    UpdateCharacterControllers();
    m_animationSystem.Update(deltaTime, m_scene);
    m_aiSystem.Update(deltaTime, m_scene,
        [this](SSB::EntityID entityID) -> SSB::Physics::Rigidbody*
        {
            const auto body = m_rigidbodies.find(entityID);
            return body == m_rigidbodies.end() ? nullptr : body->second.get();
        });
    m_scriptSystem.Update(deltaTime, m_scene, *this);
    // Exécuter la simulation physique.
    m_physicsWorld.Step(deltaTime);
    DetectAndResolveCollisions();

    // Synchroniser les positions physiques avec la scène.
        for (const auto& [entityID, body] : m_rigidbodies)
        {
            if (!body)
                continue;

            SSB::SceneEntity* entity =
                m_scene.GetEntity(entityID);

            if (!entity)
                continue;

            const SSB::Physics::Vector3& position =
                body->GetPosition();

            entity->TransformData.Position = {
                position.x,
                position.y,
                position.z

            };
        }
}

void Engine::UpdateCharacterControllers()
{
    m_movementJoystick.Update(m_input.GetTouchSystem());
    m_jumpButton.Update(m_input.GetTouchSystem());
    for (auto& [entityID, controller] : m_characterControllers)
    {
        const auto bodyEntry = m_rigidbodies.find(entityID);
        if (bodyEntry == m_rigidbodies.end() || !bodyEntry->second)
            continue;

        auto& body = *bodyEntry->second;
        SSB::Physics::Vector3 direction{};
        if (m_actionMap.IsHeld("MoveLeft",m_input)) direction.x -= 1.0f;
        if (m_actionMap.IsHeld("MoveRight",m_input)) direction.x += 1.0f;
        if (m_actionMap.IsHeld("MoveForward",m_input)) direction.z -= 1.0f;
        if (m_actionMap.IsHeld("MoveBack",m_input)) direction.z += 1.0f;
        const auto touchAxis=m_movementJoystick.GetAxis();
        direction.x += touchAxis.X; direction.z -= touchAxis.Y;

        const float length = std::sqrt(direction.x * direction.x + direction.z * direction.z);
        if (length > 1.0f)
        {
            direction.x /= length;
            direction.z /= length;
        }

        SSB::Physics::Vector3 velocity = body.GetVelocity();
        velocity.x = direction.x * controller.MoveSpeed;
        velocity.z = direction.z * controller.MoveSpeed;
        if (controller.Grounded && (m_actionMap.IsPressed("Jump",m_input)||m_jumpButton.WasPressed()))
            velocity.y = controller.JumpForce;

        controller.Grounded = false;
        body.SetVelocity(velocity);
    }
}

void Engine::DetectAndResolveCollisions()
{
    using namespace SSB::Physics;
    m_physicsContacts.clear();

    for (auto first = m_colliders.begin(); first != m_colliders.end(); ++first)
    {
        Collider& colliderA = *first->second;
        Rigidbody* bodyA = colliderA.GetBody();
        if (!colliderA.IsEnabled() || !bodyA)
            continue;

        auto second = first;
        for (++second; second != m_colliders.end(); ++second)
        {
            Collider& colliderB = *second->second;
            Rigidbody* bodyB = colliderB.GetBody();
            if (!colliderB.IsEnabled() || !bodyB || bodyA == bodyB)
                continue;

            const Vector3 positionA = colliderA.GetWorldPosition();
            const Vector3 positionB = colliderB.GetWorldPosition();
            Contact3D contact3D{};
            Contact2D contact2D{};
            bool is2D = false;

            const auto& shapeA = colliderA.GetShape();
            const auto& shapeB = colliderB.GetShape();
            const auto* boxA = std::get_if<BoxShape>(&shapeA);
            const auto* boxB = std::get_if<BoxShape>(&shapeB);
            const auto* sphereA = std::get_if<SphereShape>(&shapeA);
            const auto* sphereB = std::get_if<SphereShape>(&shapeB);
            const auto* box2DA = std::get_if<BoxShape2D>(&shapeA);
            const auto* box2DB = std::get_if<BoxShape2D>(&shapeB);
            const auto* circleA = std::get_if<CircleShape2D>(&shapeA);
            const auto* circleB = std::get_if<CircleShape2D>(&shapeB);

            if (boxA && boxB)
                contact3D = CollisionDetection::BoxBox(positionA, *boxA, positionB, *boxB);
            else if (sphereA && sphereB)
                contact3D = CollisionDetection::SphereSphere(positionA, *sphereA, positionB, *sphereB);
            else if (sphereA && boxB)
            {
                contact3D = CollisionDetection::SphereBox(positionA, *sphereA, positionB, *boxB);
                contact3D.Normal = contact3D.Normal * -1.0f;
            }
            else if (boxA && sphereB)
                contact3D = CollisionDetection::SphereBox(positionB, *sphereB, positionA, *boxA);
            else if (box2DA && box2DB)
            {
                is2D = true;
                contact2D = CollisionDetection::BoxBox2D(
                    { positionA.x, positionA.y }, *box2DA,
                    { positionB.x, positionB.y }, *box2DB);
            }
            else if (circleA && circleB)
            {
                is2D = true;
                contact2D = CollisionDetection::CircleCircle(
                    { positionA.x, positionA.y }, *circleA,
                    { positionB.x, positionB.y }, *circleB);
            }
            else if (circleA && box2DB)
            {
                is2D = true;
                contact2D = CollisionDetection::CircleBox2D(
                    { positionA.x, positionA.y }, *circleA,
                    { positionB.x, positionB.y }, *box2DB);
                contact2D.Normal = contact2D.Normal * -1.0f;
            }
            else if (box2DA && circleB)
            {
                is2D = true;
                contact2D = CollisionDetection::CircleBox2D(
                    { positionB.x, positionB.y }, *circleB,
                    { positionA.x, positionA.y }, *box2DA);
            }

            const bool colliding = is2D
                ? contact2D.IsColliding
                : contact3D.IsColliding;
            if (!colliding)
                continue;

            const bool trigger = colliderA.IsTrigger() || colliderB.IsTrigger();
            PhysicsContact reported{};
            reported.EntityA = first->first;
            reported.EntityB = second->first;
            reported.IsTrigger = trigger;
            if (is2D)
            {
                reported.Point = { contact2D.Point.x, contact2D.Point.y, 0.0f };
                reported.Normal = { contact2D.Normal.x, contact2D.Normal.y, 0.0f };
                reported.Penetration = contact2D.Penetration;
            }
            else
            {
                reported.Point = contact3D.Point;
                reported.Normal = contact3D.Normal;
                reported.Penetration = contact3D.Penetration;
            }
            m_physicsContacts.push_back(reported);

            if (!trigger && contact3D.IsColliding)
            {
                const auto controllerA = m_characterControllers.find(first->first);
                if (controllerA != m_characterControllers.end() &&
                    contact3D.Normal.y < -0.5f)
                    controllerA->second.Grounded = true;

                const auto controllerB = m_characterControllers.find(second->first);
                if (controllerB != m_characterControllers.end() &&
                    contact3D.Normal.y > 0.5f)
                    controllerB->second.Grounded = true;
            }

            if (!trigger)
            {
                if (is2D)
                    CollisionSolver::Resolve2D(
                        *bodyA, *bodyB, contact2D,
                        colliderA.GetMaterial(), colliderB.GetMaterial());
                else
                    CollisionSolver::Resolve(
                        *bodyA, *bodyB, contact3D,
                        colliderA.GetMaterial(), colliderB.GetMaterial());
            }
        }
    }

    if (m_physicsContactCallback)
    {
        for (const PhysicsContact& contact : m_physicsContacts)
            m_physicsContactCallback(contact);
    }
}

void Engine::RequestQuit() noexcept
{
    m_isRunning = false;
}

void Engine::ShutDown()
{
    if (!m_sdlInitialized && !m_isInitialized)
        return;

    ShutdownSystems();
}

void Engine::ShutdownSystems() noexcept
{
    m_isRunning = false;
    m_scriptSystem.Shutdown(m_scene, *this);
    m_coreRuntime.Shutdown();

    // Vider d'abord les pointeurs du PhysicsWorld.
    m_physicsWorld.Clear();
    m_physicsContacts.clear();
    m_characterControllers.clear();
    m_physicsContactCallback = {};
    m_aiSystem.Clear();
    m_animationSystem.Clear();
    m_lightingSystem.Clear();
    m_colliders.clear();

    // Détruire ensuite les Rigidbody possédés par Engine.
    m_rigidbodies.clear();

    m_audioSystem.Clear();
    m_audioSystem.Shutdown();
    m_jobSystem.Shutdown();

    m_scene.Clear();
    m_assetManager.Clear();
    m_platformSystem.Shutdown();

    // En mode embarqué, la fenêtre appartient à l'éditeur.
    if (!m_isEmbedded)
        m_window.Destroy();

    // SDL appartient également à l'éditeur en mode embarqué.
    if (m_sdlInitialized)

    {
        SDL_Quit();
        m_sdlInitialized = false;
    }

    m_isInitialized = false;
    m_isEmbedded = false;
}

void Engine::RegisterRuntimeServices()
{
    auto& services = m_coreRuntime.GetServices();
    services.Register<Engine>(*this);
    services.Register<SSB::Core::CoreRuntime>(m_coreRuntime);
    services.Register<SSB::Platform::PlatformSystem>(m_platformSystem);
    services.Register<Window>(m_window);
    services.Register<Input>(m_input);
    services.Register<SSB::Events::EventManager>(m_eventManager);
    services.Register<SSB::Events::EventBus>(m_eventBus);
    services.Register<SSB::Input::TouchSystem>(m_input.GetTouchSystem());
    services.Register<SSB::Input::InputActionMap>(m_actionMap);
    services.Register<SSB::Input::VirtualJoystick>(m_movementJoystick);
    services.Register<SSB::Input::VirtualButton>(m_jumpButton);
    services.Register<SSB::FrameTimer>(m_timer);
    services.Register<SSB::Scene>(m_scene);
    services.Register<SSB::AssetManager>(m_assetManager);
    services.Register<SSB::Physics::PhysicsWorld>(m_physicsWorld);
    services.Register<SSB::AI::AISystem>(m_aiSystem);
    services.Register<SSB::Animation::AnimationSystem>(m_animationSystem);
    services.Register<SSB::Lighting::LightingSystem>(m_lightingSystem);
    services.Register<SSB::AudioSystem>(m_audioSystem);
    services.Register<SSB::JobSystem>(m_jobSystem);
    services.Register<SSB::Renderer::Renderer>(m_renderer);
}

bool Engine::IsRunning() const noexcept
{
    return m_isRunning;
}

bool Engine::IsInitialized() const noexcept
{
    return m_isInitialized;
}

const Engine::Config& Engine::GetConfig() const noexcept

{
    return m_config;
}

Window& Engine::GetWindow() noexcept
{
    return m_window;
}

Input& Engine::GetInput() noexcept
{
    return m_input;
}

SSB::Input::InputActionMap& Engine::GetInputActionMap() noexcept { return m_actionMap; }
SSB::Input::VirtualJoystick& Engine::GetMovementJoystick() noexcept { return m_movementJoystick; }
SSB::Input::VirtualButton& Engine::GetJumpButton() noexcept { return m_jumpButton; }

SSB::Events::EventManager& Engine::GetEventManager() noexcept
{
    return m_eventManager;
}

SSB::Events::EventBus& Engine::GetEventBus() noexcept { return m_eventBus; }

SSB::FrameTimer& Engine::GetTimer()

noexcept
{
    return m_timer;
}

SSB::Scene& Engine::GetScene() noexcept
{
    return m_scene;
}

SSB::AssetManager& Engine::GetAssetManager() noexcept
{
    return m_assetManager;
}

SSB::Physics::PhysicsWorld& Engine::GetPhysicsWorld() noexcept
{
    return m_physicsWorld;
}


SSB::Renderer::Renderer& Engine::GetRenderer() noexcept
{
    return m_renderer;
}

SSB::JobSystem& Engine::GetJobSystem() noexcept
{
    return m_jobSystem;
}

SSB::AI::AISystem& Engine::GetAISystem() noexcept
{
    return m_aiSystem;
}

SSB::Animation::AnimationSystem& Engine::GetAnimationSystem() noexcept
{
    return m_animationSystem;
}

SSB::AudioSystem& Engine::GetAudioSystem() noexcept
{
    return m_audioSystem;
}

SSB::Core::CoreRuntime& Engine::GetCoreRuntime() noexcept
{
    return m_coreRuntime;
}

SSB::Platform::PlatformSystem& Engine::GetPlatformSystem() noexcept
{
    return m_platformSystem;
}

SSB::Lighting::LightingSystem& Engine::GetLightingSystem() noexcept
{
    return m_lightingSystem;
}

SSB::Scripting::ScriptSystem& Engine::GetScriptSystem() noexcept
{
    return m_scriptSystem;
}

