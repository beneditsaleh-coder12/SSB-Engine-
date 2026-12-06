#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace SSB::Editor
{
    using EntityID = std::uint64_t;

    enum class EditorPrimitiveType : std::uint8_t
    {
        Empty = 0,
        Cube,
        Sphere,
        Capsule,
        Cylinder,
        Cone,
        Plane
    };

    struct EditorTransform
    {
        float Position[3] = { 0.0f, 0.0f, 0.0f };
        float Rotation[3] = { 0.0f, 0.0f, 0.0f };
        float Scale[3] = { 1.0f, 1.0f, 1.0f };
    };

    enum class EditorColliderType : int
    {
        Box3D = 0,
        Sphere3D,
        Capsule3D,
        Cylinder3D,
        Plane3D,
        ConvexMesh3D,
        TriangleMesh3D,
        Box2D,
        Circle2D,

        Capsule2D,
        Polygon2D
    };

    enum class EditorRigidbodyType : int
    {
        Static = 0,
        Dynamic,
        Kinematic
    };

    struct EditorPhysicsSettings
    {
        bool RigidbodyEnabled = false;
        EditorRigidbodyType RigidbodyType =
            EditorRigidbodyType::Dynamic;

        bool ColliderEnabled = false;
        EditorColliderType ColliderType =
            EditorColliderType::Box3D;

        bool IsTrigger = false;
        float Mass = 1.0f;
        float GravityScale = 1.0f;
        float LinearDamping = 0.0f;
        float StaticFriction = 0.6f;
        float DynamicFriction = 0.4f;
        float Restitution = 0.0f;
    };

    struct EditorPhysicsWorldSettings
    {
        float Gravity[3] = { 0.0f, -9.81f, 0.0f };
        float FixedTimeStep = 1.0f / 60.0f;
        int MaxSubSteps = 8;
    };

    struct EditorCharacterControllerSettings
    {
        bool Enabled = false;
        float MoveSpeed = 5.0f;
        float JumpForce = 5.0f;
    };

    enum class EditorAIBehavior : int
    {
        Idle = 0,
        Patrol,
        SeekTarget,
        FleeTarget,
        Wander,
        Guard,
        NavigateToTarget
    };

    struct EditorAISettings
    {
        bool Enabled = false;
        EditorAIBehavior Behavior = EditorAIBehavior::Patrol;
        EntityID TargetEntity = 0;
        float MoveSpeed = 2.5f;
        float PatrolRadius = 4.0f;
        float StopDistance = 1.0f;
        float SightRadius = 30.0f;
        float Acceleration = 12.0f;
        float WanderRadius = 2.0f;
    };

    struct EditorCameraSettings
    {
        bool Enabled = false;
        bool Primary = false;
        float FieldOfViewDegrees = 60.0f;
        float NearPlane = 0.1f;
        float FarPlane = 1000.0f;
    };

    struct EditorSpinAnimationSettings
    {
        bool Enabled = false;
        float DegreesPerSecond[3] = { 0.0f, 45.0f, 0.0f };
        float PositionAmplitude[3] = { 0.0f, 0.0f, 0.0f };
        float ScaleAmplitude[3] = { 0.0f, 0.0f, 0.0f };
        float FrequencyHz = 1.0f;
        float PlaybackSpeed = 1.0f;
        bool Paused = false;
    };

    struct EditorAnimationKeyframe { float Time=0.0f; float Position[3]{}; float RotationDegrees[3]{}; float Scale[3]={1,1,1}; };

    enum class EditorLightType : int { Directional = 0, Point, Spot };
    struct EditorMaterialSettings {
        float BaseColor[4] = { 0.72f, 0.74f, 0.79f, 1.0f };
        float AmbientStrength = 0.18f;
        float Roughness = 0.65f;
        float Metallic = 0.0f;
        std::string AlbedoTexturePath{};
    };
    struct EditorLightSettings {
        bool Enabled = false;
        EditorLightType Type = EditorLightType::Point;
        float Color[3] = { 1.0f, 0.96f, 0.88f };
        float Intensity = 2.0f;
        float Range = 10.0f;
        float InnerConeDegrees = 20.0f;
        float OuterConeDegrees = 30.0f;
        bool CastShadows = false;
    };

    struct EditorEntity
    {
        EntityID ID = 0;
        std::string Name = "Entity";

        EntityID ParentID = 0;
        std::vector<EntityID> Children;

        EditorTransform Transform;

        EditorPrimitiveType PrimitiveType =
            EditorPrimitiveType::Empty;

        bool Active = true;

        EditorPhysicsSettings Physics{};
        EditorCharacterControllerSettings CharacterController{};
        EditorAISettings AI{};
        EditorCameraSettings Camera{};
        EditorSpinAnimationSettings SpinAnimation{};
        std::string AnimationClipName="New Clip";
        bool AnimationClipLoop=true;
        bool AnimationClipPlaying=false;
        bool AnimationRequestCrossFade=false;
        float AnimationCrossFadeSeconds=0.25f;
        std::vector<EditorAnimationKeyframe> AnimationKeys{};
        EditorMaterialSettings Material{};
        EditorLightSettings Light{};
        std::string ModelAssetPath{};
        std::string ScriptClassName{};

        EditorPrimitiveType Primitive{ EditorPrimitiveType::Empty };
    };


    class EditorScene
    {
    public:
        explicit EditorScene(std::string name = "Untitled Scene");

        const std::string& GetName() const noexcept;
        void SetName(std::string name);

        EntityID CreateEntity(
            const std::string& name = "Entity"
        );

        EntityID CreatePrimitive(
            EditorPrimitiveType type
        );

        bool DestroyEntity(EntityID entityID);

        EditorEntity* GetEntity(EntityID entityID) noexcept;

        const EditorEntity* GetEntity(
            EntityID entityID
        ) const noexcept;

        bool HasEntity(EntityID entityID) const noexcept;

        const std::vector<EntityID>&
            GetEntityOrder() const noexcept;

        std::size_t GetEntityCount() const noexcept;

        EditorPhysicsWorldSettings& GetPhysicsWorldSettings() noexcept;
        const EditorPhysicsWorldSettings& GetPhysicsWorldSettings() const noexcept;
        bool& GetShadowsEnabled() noexcept { return m_ShadowsEnabled; }
        bool GetShadowsEnabled() const noexcept { return m_ShadowsEnabled; }

        void Clear();

    private:
        EntityID GenerateEntityID() noexcept;

        std::string m_Name;
        EntityID m_NextEntityID = 1;

        std::unordered_map<EntityID, EditorEntity> m_Entities;
        std::vector<EntityID> m_EntityOrder;
        EditorPhysicsWorldSettings m_PhysicsWorldSettings{};
        bool m_ShadowsEnabled{ true };
    };
}

