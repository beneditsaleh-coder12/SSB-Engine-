#pragma once

#include "SceneAPI.h"
#include "../../../../Math/Include/SSB/Math/Transform.h"
#include <SSB/Camera/Camera.h>

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace SSB
{
    enum class SceneLightType : std::uint8_t { Directional = 0, Point, Spot };
    struct MaterialComponent {
        float BaseColor[4]{ 0.72f, 0.74f, 0.79f, 1.0f };
        float AmbientStrength{ 0.18f };
        float Roughness{ 0.65f };
        float Metallic{ 0.0f };
        std::string AlbedoTexturePath{};
    };
    struct LightComponent {
        bool Enabled{ false };
        SceneLightType Type{ SceneLightType::Point };
        float Color[3]{ 1.0f, 0.96f, 0.88f };
        float Intensity{ 2.0f };
        float Range{ 10.0f };
        float InnerConeDegrees{ 20.0f };
        float OuterConeDegrees{ 30.0f };
        bool CastShadows{ false };
    };
    enum class PrimitiveType : std::uint8_t
    {
        Empty = 0,
        Cube,
        Sphere,
        Capsule,
        Cyllinder,
        Cone,
        Plane
    };

    using EntityID = std::uint64_t;

    class SSB_SCENE_API SceneEntity
    {
    public:
        explicit SceneEntity(EntityID id, std::string name = "Entity");

        EntityID ID{ 0 };
        std::string Name{ "Entity" };

        EntityID ParentID{ 0 };
        std::vector<EntityID> Children;

        Transform TransformData{};
        bool Active{ true };

        PrimitiveType Primitive{ PrimitiveType::Empty };
        std::string ModelAssetPath{};
        std::string ScriptClassName{};
        CameraComponent Camera{};
        MaterialComponent Material{};
        LightComponent Light{};
    };
}


