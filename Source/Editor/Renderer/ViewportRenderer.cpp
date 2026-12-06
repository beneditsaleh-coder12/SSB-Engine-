#include "ViewportRenderer.h"
#include "../Scene/EditorScene.h"
#include "PrimitiveMesh.h"
#include "RendererMaterial.h"
#include "TextureAssetCache.h"
#include "../Assets/AssimpModelIO.h"

#include <glad/gl.h>
#include <cmath>
#include <algorithm>
#include <iterator>

namespace SSB::Editor
{
    ViewportRenderer::~ViewportRenderer()
    {
        Shutdown();
    }

    namespace
    {
        constexpr float DegreesToRadians = 0.017453292519943295f;

        void BuildModelMatrix(
            const EditorTransform& transform,
            float* matrix)
        {
            const float x = transform.Rotation[0]

                * DegreesToRadians;
            const float y = transform.Rotation[1] * DegreesToRadians;
            const float z = transform.Rotation[2] * DegreesToRadians;

            const float cx = std::cos(x);
            const float sx = std::sin(x);
            const float cy = std::cos(y);
            const float sy = std::sin(y);
            const float cz = std::cos(z);
            const float sz = std::sin(z);

            const float sxScale = transform.Scale[0];
            const float syScale = transform.Scale[1];
            const float szScale = transform.Scale[2];

            matrix[0] = cz * cy * sxScale;

            matrix[1] = sz * cy * sxScale;
            matrix[2] = -sy * sxScale;
            matrix[3] = 0.0f;

            matrix[4] = (cz * sy * sx - sz * cx) * syScale;
            matrix[5] = (sz * sy * sx + cz * cx) * syScale;
            matrix[6] = cy * sx * syScale;
            matrix[7] = 0.0f;

            matrix[8] = (cz * sy * cx + sz * sx) * szScale;
            matrix[9] = (sz * sy * cx - cz * sx) * szScale;
            matrix[10] = cy * cx * szScale;
            matrix[11] = 0.0f;

            matrix[12] = transform.Position[0];
            matrix[13] = transform.Position[1];
            matrix[14] = transform.Position[2];

            matrix[15] = 1.0f;
        }

        Mesh BuildEditorPrimitiveMesh(EditorPrimitiveType type)
        {
            switch (type)
            {
            case EditorPrimitiveType::Cube:
                return PrimitiveMesh::CreateCube();

            case EditorPrimitiveType::Plane:
                return PrimitiveMesh::CreatePlane();

            case EditorPrimitiveType::Sphere:
                return PrimitiveMesh::CreateSphere();

            case EditorPrimitiveType::Capsule:
                return PrimitiveMesh::CreateCapsule();

            case EditorPrimitiveType::Cylinder:
                return PrimitiveMesh::CreateCylinder();

            case EditorPrimitiveType::Cone:
                return PrimitiveMesh::CreateCone();

            default:
                return {};
            }
        }

        Mesh BuildRuntimePrimitiveMesh(SSB::PrimitiveType type)
        {
            switch (type)
            {
            case SSB::PrimitiveType::Cube:
                return PrimitiveMesh::CreateCube();

            case SSB::PrimitiveType::Plane:
                return PrimitiveMesh::CreatePlane();

            case SSB::PrimitiveType::Sphere:
                return

                    PrimitiveMesh::CreateSphere();

            case SSB::PrimitiveType::Capsule:
                return PrimitiveMesh::CreateCapsule();

            case SSB::PrimitiveType::Cyllinder:
                return PrimitiveMesh::CreateCylinder();

            case SSB::PrimitiveType::Cone:
                return PrimitiveMesh::CreateCone();

            default:
                return {};
            }
        }

        std::vector<SSB::Lighting::LightData> BuildEditorLights(
            const EditorScene& scene, const DirectionalLight& fallback)
        {
            std::vector<SSB::Lighting::LightData> lights;
            for (EntityID id : scene.GetEntityOrder()) {
                const EditorEntity* entity = scene.GetEntity(id);
                if (!entity || !entity->Active || !entity->Light.Enabled) continue;
                float model[16]{}; BuildModelMatrix(entity->Transform, model);
                SSB::Lighting::LightData data{};
                data.Entity = id; data.Type = static_cast<SSB::SceneLightType>(entity->Light.Type);
                data.Position = {entity->Transform.Position[0],entity->Transform.Position[1],entity->Transform.Position[2]};
                SSB::Vector3 direction{-model[8],-model[9],-model[10]};
                data.Direction = direction.Normalized();
                data.Color = {entity->Light.Color[0],entity->Light.Color[1],entity->Light.Color[2]};
                data.Intensity = entity->Light.Intensity; data.Range = entity->Light.Range;
                data.InnerConeDegrees = entity->Light.InnerConeDegrees;
                data.OuterConeDegrees = entity->Light.OuterConeDegrees;
                data.CastShadows = entity->Light.CastShadows;
                lights.push_back(data);
            }
            std::stable_sort(lights.begin(),lights.end(),[](const auto& a,const auto& b){
                const bool sa=a.CastShadows&&a.Type==SSB::SceneLightType::Directional;
                const bool sb=b.CastShadows&&b.Type==SSB::SceneLightType::Directional;
                if(sa!=sb)return sa;return a.Entity<b.Entity;
            });
            if (lights.empty()) {
                SSB::Lighting::LightData light{};
                light.Type = SSB::SceneLightType::Directional;
                light.Direction = {fallback.Direction[0],fallback.Direction[1],fallback.Direction[2]};
                light.Color = {fallback.Color[0],fallback.Color[1],fallback.Color[2]};
                light.Intensity = fallback.Intensity;
                lights.push_back(light);
            }
            return lights;
        }

        RenderMaterial BuildMaterial(const EditorMaterialSettings& settings)
        {
            RenderMaterial material{};
            std::copy(std::begin(settings.BaseColor),std::end(settings.BaseColor),std::begin(material.BaseColor));
            material.AmbientStrength = settings.AmbientStrength;
            material.Roughness = settings.Roughness; material.Metallic = settings.Metallic;
            material.AlbedoTexturePath = settings.AlbedoTexturePath;
            return material;
        }

        void MultiplyMatrix4(const float* a, const float* b, float* out)
        {
            for(int c=0;c<4;++c)for(int r=0;r<4;++r)for(int k=0;k<4;++k)
                out[c*4+r]+=a[k*4+r]*b[c*4+k];
        }

        bool BuildDirectionalShadowMatrix(const SSB::Lighting::LightData& light,
            const float* target, float* out)
        {
            SSB::Vector3 forward = light.Direction.Normalized();
            if (forward.LengthSquared() < 0.5f) return false;
            SSB::Vector3 up{0.0f,1.0f,0.0f};
            if(std::abs(SSB::Vector3::Dot(forward,up))>0.95f) up={0.0f,0.0f,1.0f};
            const SSB::Vector3 side=SSB::Vector3::Cross(forward,up).Normalized();
            const SSB::Vector3 realUp=SSB::Vector3::Cross(side,forward).Normalized();
            const SSB::Vector3 center{target[0],target[1],target[2]};
            const SSB::Vector3 eye=center-forward*40.0f;
            float view[16]{};
            view[0]=side.X;view[4]=side.Y;view[8]=side.Z;view[12]=-SSB::Vector3::Dot(side,eye);
            view[1]=realUp.X;view[5]=realUp.Y;view[9]=realUp.Z;view[13]=-SSB::Vector3::Dot(realUp,eye);
            view[2]=-forward.X;view[6]=-forward.Y;view[10]=-forward.Z;view[14]=SSB::Vector3::Dot(forward,eye);view[15]=1.0f;
            constexpr float nearPlane=0.1f,farPlane=100.0f,radius=35.0f;
            float projection[16]{};projection[0]=1.0f/radius;projection[5]=1.0f/radius;
            projection[10]=-2.0f/(farPlane-nearPlane);projection[14]=-(farPlane+nearPlane)/(farPlane-nearPlane);projection[15]=1.0f;
            std::fill(out,out+16,0.0f);MultiplyMatrix4(projection,view,out);return true;
        }
    }

    bool ViewportRenderer::Initialize()
    {
        if (m_Initialized)
            return true;

        if (!m_SkyRenderer.Initialize())
        {
            Shutdown();
            return false;
        }

        if (!m_GridRenderer.Initialize())
        {

            Shutdown();
            return false;
        }

        if (!m_CubeRenderer.Initialize())
        {
            Shutdown();
            return false;
        }

        if (!m_MeshRenderer.Initialize())
        {
            Shutdown();
            return false;
        }

        if (!m_ColliderRenderer.Initialize())
        {
            Shutdown();
            return false;
        }

        m_Initialized = true;
        return true;
    }

    void ViewportRenderer::Render(

        const float* viewProjection,
        const float* inverseViewProjection,
        const float* cameraPosition,
        float timeSeconds,
        const EditorEntity* entity) const
    {
        if (!m_Initialized || !viewProjection ||
            !inverseViewProjection || !cameraPosition)
            return;

        m_SkyRenderer.Render(
            inverseViewProjection,
            cameraPosition,
            timeSeconds);

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        glDepthMask(GL_TRUE);

        const float noShadowMatrix[16]{1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
        if (entity && entity->Active)

        {
            float model[16]{};
            BuildModelMatrix(entity->Transform, model);

            const Mesh mesh =
                BuildEditorPrimitiveMesh(entity->PrimitiveType);

            if (mesh.IsValid() && m_MeshRenderer.UploadMesh(mesh))
            {
                const RenderMaterial material = BuildMaterial(entity->Material);
                m_MeshRenderer.Render(
                    viewProjection,
                    model,
                    cameraPosition,
                    noShadowMatrix,
                    false,
                    material,
                    BuildEditorLights(EditorScene{}, m_DirectionalLight),
                    TextureAssetCache::Load(material.AlbedoTexturePath));
            }
        }

        m_GridRenderer.Render(viewProjection);
    }

    void ViewportRenderer::RenderScene(
        const float* viewProjection,
        const float* inverseViewProjection,
        const float* cameraPosition,
        float timeSeconds,
        const EditorScene& scene,
        bool showPhysicsColliders) const
    {
        if (!m_Initialized || !viewProjection ||
            !inverseViewProjection || !cameraPosition)
            return;

        m_SkyRenderer.Render(
            inverseViewProjection,
            cameraPosition,
            timeSeconds);

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        glDepthMask(GL_TRUE);

        const auto lights = BuildEditorLights(scene, m_DirectionalLight);
        float shadowMatrix[16]{1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
        const bool shadowsEnabled = scene.GetShadowsEnabled() && !lights.empty() &&
            lights[0].CastShadows && lights[0].Type == SSB::SceneLightType::Directional &&
            BuildDirectionalShadowMatrix(lights[0], cameraPosition, shadowMatrix);
        if (shadowsEnabled && m_MeshRenderer.BeginShadowPass(shadowMatrix)) {
            for (EntityID id : scene.GetEntityOrder()) {
                const EditorEntity* e=scene.GetEntity(id); if(!e||!e->Active)continue;
                float model[16]{};BuildModelMatrix(e->Transform,model);
                if(!e->ModelAssetPath.empty()) {
                    if(const auto* meshes=AssimpModelIO::GetMeshes(e->ModelAssetPath))for(const Mesh& mesh:*meshes)
                        if(m_MeshRenderer.UploadMesh(mesh))m_MeshRenderer.RenderShadow(model);
                } else {const Mesh mesh=BuildEditorPrimitiveMesh(e->PrimitiveType);
                    if(mesh.IsValid()&&m_MeshRenderer.UploadMesh(mesh))m_MeshRenderer.RenderShadow(model);}
            }
            m_MeshRenderer.EndShadowPass();
        }

        for (EntityID entityID : scene.GetEntityOrder())
        {
            const EditorEntity* entity = scene.GetEntity(entityID);

            if (!entity || !entity->Active)
                continue;

            float model[16]{};
            BuildModelMatrix(entity->Transform, model);

            const RenderMaterial material = BuildMaterial(entity->Material);
            auto renderMesh=[&](const Mesh& mesh){if(mesh.IsValid()&&m_MeshRenderer.UploadMesh(mesh))m_MeshRenderer.Render(
                viewProjection,model,cameraPosition,shadowMatrix,shadowsEnabled,material,lights,
                TextureAssetCache::Load(material.AlbedoTexturePath));};
            if(!entity->ModelAssetPath.empty()) {
                if(const auto* meshes=AssimpModelIO::GetMeshes(entity->ModelAssetPath))for(const Mesh& mesh:*meshes)renderMesh(mesh);
            } else renderMesh(BuildEditorPrimitiveMesh(entity->PrimitiveType));
        }

        if (showPhysicsColliders)
        {
            for (EntityID entityID : scene.GetEntityOrder())
            {
                const EditorEntity* entity = scene.GetEntity(entityID);
                if (!entity || !entity->Active ||
                    (!entity->Physics.ColliderEnabled &&
                     !entity->CharacterController.Enabled))
                    continue;

                float model[16]{};
                BuildModelMatrix(entity->Transform, model);
                const EditorColliderType colliderType =
                    entity->Physics.ColliderEnabled
                    ? entity->Physics.ColliderType
                    : EditorColliderType::Sphere3D;
                m_ColliderRenderer.Render(
                    viewProjection, model, colliderType);
            }
        }

        m_GridRenderer.Render(viewProjection);
    }

    void ViewportRenderer::RenderRuntimeScene(
        const float* viewProjection,
        const float* inverseViewProjection,
        const float* cameraPosition,

        float timeSeconds,
        const SSB::Scene& scene,
        const std::vector<SSB::Lighting::LightData>& lights,
        bool sceneShadowsEnabled) const
    {
        if (!m_Initialized || !viewProjection ||
            !inverseViewProjection || !cameraPosition)
            return;

        m_SkyRenderer.Render(
            inverseViewProjection,
            cameraPosition,
            timeSeconds);

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        glDepthMask(GL_TRUE);

        std::vector<SSB::Lighting::LightData> activeLights = lights;
        if (activeLights.empty()) {
            SSB::Lighting::LightData fallback{};
            fallback.Type = SSB::SceneLightType::Directional;
            fallback.Direction = {-0.4f,-1.0f,-0.3f};
            fallback.Intensity = 1.0f;
            activeLights.push_back(fallback);
        }
        float shadowMatrix[16]{1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
        const bool shadowsEnabled = sceneShadowsEnabled && !activeLights.empty() &&
            activeLights[0].CastShadows && activeLights[0].Type == SSB::SceneLightType::Directional &&
            BuildDirectionalShadowMatrix(activeLights[0], cameraPosition, shadowMatrix);
        if (shadowsEnabled && m_MeshRenderer.BeginShadowPass(shadowMatrix)) {
            for (const auto& [id,e] : scene.GetEntities()) {
                (void)id; if(!e||!e->Active)continue;
                const SSB::Matrix4 model=e->TransformData.GetMatrix();
                if(!e->ModelAssetPath.empty()) {
                    if(const auto* meshes=AssimpModelIO::GetMeshes(e->ModelAssetPath))for(const Mesh& mesh:*meshes)
                        if(m_MeshRenderer.UploadMesh(mesh))m_MeshRenderer.RenderShadow(model.M);
                } else {const Mesh mesh=BuildRuntimePrimitiveMesh(e->Primitive);
                    if(mesh.IsValid()&&m_MeshRenderer.UploadMesh(mesh))m_MeshRenderer.RenderShadow(model.M);}
            }
            m_MeshRenderer.EndShadowPass();
        }

        for (const auto& [entityID, entityPointer] : scene.GetEntities())
        {
            (void)entityID;


            if (!entityPointer || !entityPointer->Active)
                continue;

            const SSB::Matrix4 modelMatrix =
                entityPointer->TransformData.GetMatrix();

            // Le type Runtime détermine maintenant le mesh à afficher.
            const RenderMaterial material=[&]{RenderMaterial m{};
                std::copy(std::begin(entityPointer->Material.BaseColor),std::end(entityPointer->Material.BaseColor),std::begin(m.BaseColor));
                m.AmbientStrength=entityPointer->Material.AmbientStrength;m.Roughness=entityPointer->Material.Roughness;m.Metallic=entityPointer->Material.Metallic;
                m.AlbedoTexturePath=entityPointer->Material.AlbedoTexturePath;return m;}();
            auto renderMesh=[&](const Mesh& mesh){if(mesh.IsValid()&&m_MeshRenderer.UploadMesh(mesh))m_MeshRenderer.Render(
                viewProjection,modelMatrix.M,cameraPosition,shadowMatrix,shadowsEnabled,material,activeLights,
                TextureAssetCache::Load(material.AlbedoTexturePath));};
            if(!entityPointer->ModelAssetPath.empty()) {
                if(const auto* meshes=AssimpModelIO::GetMeshes(entityPointer->ModelAssetPath))for(const Mesh& mesh:*meshes)renderMesh(mesh);
            } else renderMesh(BuildRuntimePrimitiveMesh(entityPointer->Primitive));
        }

        m_GridRenderer.Render(viewProjection);
    }

    void ViewportRenderer::Shutdown()
    {
        m_MeshRenderer.Shutdown();
        m_ColliderRenderer.Shutdown();
        m_CubeRenderer.Shutdown();
        m_GridRenderer.Shutdown();
        m_SkyRenderer.Shutdown();

        m_Initialized = false;
    }


    bool ViewportRenderer::IsInitialized() const
    {
        return m_Initialized;
    }

    DirectionalLight& ViewportRenderer::GetDirectionalLight()
    {
        return m_DirectionalLight;
    }

    const DirectionalLight& ViewportRenderer::GetDirectionalLight() const
    {
        return m_DirectionalLight;
    }
}

