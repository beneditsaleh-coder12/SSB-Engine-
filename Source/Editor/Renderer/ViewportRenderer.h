#pragma once

#include "DirectionalLight.h"
#include "GridRenderer.h"
#include "CubeRenderer.h"
#include "SkyRenderer.h"
#include "MeshRenderer.h"
#include "ColliderRenderer.h"

#include "../../Runtime/Scene/Include/SSB/Scene/Scene.h"

namespace SSB::Editor
{
    struct EditorEntity;
    class EditorScene;

    class ViewportRenderer
    {
    public:
        ViewportRenderer() = default;

        ~ViewportRenderer();

        ViewportRenderer(const ViewportRenderer&) = delete;
        ViewportRenderer& operator=(const ViewportRenderer&) = delete;

        bool Initialize();

        void Render(
            const float* viewProjection,
            const float* inverseViewProjection,
            const float* cameraPosition,
            float timeSeconds,
            const EditorEntity* entity
        ) const;

        void RenderScene(
            const float* viewProjection,
            const float* inverseViewProjection,
            const float* cameraPosition,

            float timeSeconds,
            const EditorScene& scene,
            bool showPhysicsColliders = false
        ) const;

        void RenderRuntimeScene(
            const float* viewProjection,
            const float* inverseViewProjection,
            const float* cameraPosition,
            float timeSeconds,
            const SSB::Scene& scene,
            const std::vector<SSB::Lighting::LightData>& lights,
            bool shadowsEnabled
        ) const;

        void Shutdown();

        bool IsInitialized() const;

        DirectionalLight& GetDirectionalLight();
        const DirectionalLight& GetDirectionalLight() const;

    private:

        SkyRenderer m_SkyRenderer;
        GridRenderer m_GridRenderer;
        CubeRenderer m_CubeRenderer;
        mutable MeshRenderer m_MeshRenderer;
        ColliderRenderer m_ColliderRenderer;

        DirectionalLight m_DirectionalLight;

        bool m_Initialized = false;
    };
}

