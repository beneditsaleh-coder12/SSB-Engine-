#include "EditorSceneSync.h"

#include <SSB/Math/Quaternion.h>
#include <SSB/Math/Vector3.h>

#include<cstdint>
#include <algorithm>
#include <iterator>

namespace SSB::Editor
{
    bool SynchronizeEditorScene(
        const EditorScene& editorScene,

        SSB::Scene& runtimeScene,
        RuntimeEntityMap& entityMap)
    {
        constexpr float DegreesToRadians = 0.017453292519943295f;

        runtimeScene.Clear();
        entityMap.clear();

        const auto& entityOrder = editorScene.GetEntityOrder();

        // Première passe : création des entités.
        for (const EntityID editorID : entityOrder)
        {
            const EditorEntity* source = editorScene.GetEntity(editorID);

            if (!source)

                continue;

            SSB::SceneEntity* destination =
                runtimeScene.CreateEntity(source->Name);

            if (!destination)
            {
                runtimeScene.Clear();
                entityMap.clear();
                return false;
            }

            destination->Active = source->Active;
            destination->ModelAssetPath = source->ModelAssetPath;
            destination->ScriptClassName = source->ScriptClassName;
            destination->Camera.Enabled = source->Camera.Enabled;
            destination->Camera.Primary = source->Camera.Primary;
            destination->Camera.FieldOfViewDegrees = source->Camera.FieldOfViewDegrees;
            destination->Camera.NearPlane = source->Camera.NearPlane;
            destination->Camera.FarPlane = source->Camera.FarPlane;
            std::copy(std::begin(source->Material.BaseColor), std::end(source->Material.BaseColor), std::begin(destination->Material.BaseColor));
            destination->Material.AmbientStrength = source->Material.AmbientStrength;
            destination->Material.Roughness = source->Material.Roughness;
            destination->Material.Metallic = source->Material.Metallic;
            destination->Material.AlbedoTexturePath = source->Material.AlbedoTexturePath;
            destination->Light.Enabled = source->Light.Enabled;
            destination->Light.Type = static_cast<SSB::SceneLightType>(source->Light.Type);
            std::copy(std::begin(source->Light.Color), std::end(source->Light.Color), std::begin(destination->Light.Color));
            destination->Light.Intensity = source->Light.Intensity;
            destination->Light.Range = source->Light.Range;
            destination->Light.InnerConeDegrees = source->Light.InnerConeDegrees;
            destination->Light.OuterConeDegrees = source->Light.OuterConeDegrees;
            destination->Light.CastShadows = source->Light.CastShadows;

            switch (source->PrimitiveType)
            {
            case EditorPrimitiveType::Cube:
                destination->Primitive = SSB::PrimitiveType::Cube;

                break;

            case EditorPrimitiveType::Plane:
                destination->Primitive = SSB::PrimitiveType::Plane;
                break;

            case EditorPrimitiveType::Sphere:
                destination->Primitive = SSB::PrimitiveType::Sphere;
                break;

                case EditorPrimitiveType::Cylinder:
                destination->Primitive = SSB::PrimitiveType::Cyllinder;
                break;

                case EditorPrimitiveType::Capsule:
                    destination->Primitive = SSB::PrimitiveType::Capsule;
                    break;

            case EditorPrimitiveType::Cone:
                destination->Primitive = SSB::PrimitiveType::Cone;
                break;

            default:
                destination->Primitive = SSB::PrimitiveType::Empty;
                break;
            }

            destination->TransformData.Position = SSB::Vector3{
                source->Transform.Position[0],

                source->Transform.Position[1],
                source->Transform.Position[2]
            };

            destination->TransformData.Scale = SSB::Vector3{
                source->Transform.Scale[0],
                source->Transform.Scale[1],
                source->Transform.Scale[2]
            };

            const SSB::Vector3 rotationRadians{
                source->Transform.Rotation[0] * DegreesToRadians,
                source->Transform.Rotation[1] * DegreesToRadians,
                source->Transform.Rotation[2] * DegreesToRadians
            };

            destination -> TransformData.Rotation = SSB::Quaternion::FromEuler(rotationRadians);

            entityMap.emplace(editorID, destination->ID);
        }

        // Deuxième passe : reconstruction de la hiérarchie.
        for (const EntityID editorID : entityOrder)
        {
            const EditorEntity* source = editorScene.GetEntity(editorID);

            if (!source || source->ParentID == 0)
                continue;

            const auto child =

                entityMap.find(editorID);
            const auto parent = entityMap.find(source->ParentID);

            if (child == entityMap.end() || parent == entityMap.end())
            {
                runtimeScene.Clear();
                entityMap.clear();
                return false;
            }

            if (!runtimeScene.SetParent(child->second, parent->second))
            {
                runtimeScene.Clear();
                entityMap.clear();
                return false;
            }
        }

        return true;
    }
}

