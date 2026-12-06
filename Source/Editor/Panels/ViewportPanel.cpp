#include "ViewportPanel.h"

#include "../Core/EditorContext.h"
#include "../Assets/AssimpModelIO.h"

#include <glad/gl.h>
#include <SSB/UI/Immediate.h>

#include <algorithm>
#include <array>

#include <chrono>
#include <cmath>
#include <cstdint>
#include <limits>

namespace SSB::Editor
{
    namespace
    {
        using Clock = std::chrono::steady_clock;

        const auto StartTime = Clock::now();

        constexpr float Pi = 3.14159265358979323846f;
        constexpr float RadiansToDegrees = 180.0f / Pi;

        float GetElapsedTime() noexcept
        {
            return std::chrono::duration<float>(

                Clock::now() - StartTime
            ).count();
        }

        Mat4 MultiplyMatrices(
            const Mat4& a,
            const Mat4& b
        ) noexcept
        {
            Mat4 result{};

            for (int column = 0; column < 4; ++column)
            {
                for (int row = 0; row < 4; ++row)
                {
                    for (int k = 0; k < 4; ++k)
                    {
                        result.elements[column * 4 + row] +=
                            a.elements[k * 4 + row] *

                            b.elements[column * 4 + k];
                    }
                }
            }

            return result;
        }

        bool InvertMatrix(
            const Mat4& matrix,
            Mat4& result
        ) noexcept
        {
            float augmented[4][8]{};

            for (int row = 0; row < 4; ++row)
            {
                for (int column = 0; column < 4; ++column)
                {
                    augmented[row][column] =

                        matrix.elements[column * 4 + row];
                }

                augmented[row][row + 4] = 1.0f;
            }

            for (int column = 0; column < 4; ++column)
            {
                int pivot = column;

                for (int row = column + 1; row < 4; ++row)
                {
                    if (std::abs(augmented[row][column]) >
                        std::abs(augmented[pivot][column]))
                    {
                        pivot = row;

                    }
                }

                if (std::abs(augmented[pivot][column]) < 0.000001f)
                    return false;

                if (pivot != column)
                {
                    for (int k = 0; k < 8; ++k)
                    {
                        std::swap(
                            augmented[column][k],
                            augmented[pivot][k]
                        );
                    }
                }

                const float divisor = augmented[column][column];

                for (int k = 0; k < 8; ++k)
                    augmented[column][k] /= divisor;

                for (int row = 0; row < 4; ++row)
                {
                    if (row == column)
                        continue;

                    const float factor = augmented[row][column];

                    for (int k = 0; k < 8; ++k)
                    {
                        augmented[row][k] -=
                            factor * augmented[column][k];
                    }
                }
            }

            for (int row = 0; row < 4; ++row)
            {
                for (int column = 0; column < 4; ++column)
                {
                    result.elements[column * 4 + row] =
                        augmented[row][column + 4];
                }
            }

            return true;
        }

        bool ProjectToScreen(
            const Mat4& viewProjection,
            const Vec3& position,
            const SSB::UI::Immediate::Float2& imagePosition,
            const SSB::UI::Immediate::Float2& imageSize,
            SSB::UI::Immediate::Float2& screenPosition
        )

        {
            const float x =
                viewProjection.elements[0] * position.x +
                viewProjection.elements[4] * position.y +
                viewProjection.elements[8] * position.z +
                viewProjection.elements[12];

            const float y =
                viewProjection.elements[1] * position.x +
                viewProjection.elements[5] * position.y +
                viewProjection.elements[9] * position.z +
                viewProjection.elements[13];

            const float w =
                viewProjection.elements[3] *

                position.x +
                viewProjection.elements[7] * position.y +
                viewProjection.elements[11] * position.z +
                viewProjection.elements[15];

            if (w <= 0.0001f)
                return false;

            const float ndcX = x / w;
            const float ndcY = y / w;

            screenPosition.x =
                imagePosition.x +
                (ndcX + 1.0f) * 0.5f * imageSize.x;

            screenPosition.y =
                imagePosition.y +
                (1.0f - ndcY) * 0.5f * imageSize.y;

            return true;
        }

        EntityID PickEntity(const EditorScene& scene, const Mat4& inv, const SSB::UI::Immediate::Float2& mouse,
            const SSB::UI::Immediate::Float2& imagePosition, const SSB::UI::Immediate::Float2& imageSize)
        {
            const float nx = 2.0f * (mouse.x-imagePosition.x)/imageSize.x-1.0f;
            const float ny = 1.0f-2.0f*(mouse.y-imagePosition.y)/imageSize.y;
            auto unproject = [&](float z, Vec3& p) {
                const float x=inv.elements[0]*nx+inv.elements[4]*ny+inv.elements[8]*z+inv.elements[12];
                const float y=inv.elements[1]*nx+inv.elements[5]*ny+inv.elements[9]*z+inv.elements[13];
                const float zz=inv.elements[2]*nx+inv.elements[6]*ny+inv.elements[10]*z+inv.elements[14];
                const float w=inv.elements[3]*nx+inv.elements[7]*ny+inv.elements[11]*z+inv.elements[15];
                if(std::abs(w)<1e-6f)return false; p={x/w,y/w,zz/w};return true; };
            Vec3 nearPoint{},farPoint{}; if(!unproject(-1,nearPoint)||!unproject(1,farPoint))return 0;
            Vec3 d{farPoint.x-nearPoint.x,farPoint.y-nearPoint.y,farPoint.z-nearPoint.z};
            const float len=std::sqrt(d.x*d.x+d.y*d.y+d.z*d.z); if(len<1e-6f)return 0;
            d={d.x/len,d.y/len,d.z/len}; float nearest=std::numeric_limits<float>::max(); EntityID result=0;
            for(EntityID id:scene.GetEntityOrder()) { const auto* e=scene.GetEntity(id); if(!e||!e->Active)continue;
                const Vec3 c{e->Transform.Position[0],e->Transform.Position[1],e->Transform.Position[2]};
                const float scale=std::max({std::abs(e->Transform.Scale[0]),std::abs(e->Transform.Scale[1]),std::abs(e->Transform.Scale[2]),0.001f});
                float localRadius = e->PrimitiveType == EditorPrimitiveType::Cube ? 0.8660254f : 0.5f;
                if (!e->ModelAssetPath.empty()) {
                    if (const auto* meshes = AssimpModelIO::GetMeshes(e->ModelAssetPath)) {
                        float radiusSquared = 0.0f;
                        for (const Mesh& mesh : *meshes) for (const MeshVertex& vertex : mesh.Vertices) {
                            const float x=vertex.Position[0], y=vertex.Position[1], z=vertex.Position[2];
                            radiusSquared=std::max(radiusSquared,x*x+y*y+z*z);
                        }
                        if (radiusSquared > 0.0f) localRadius=std::sqrt(radiusSquared);
                    }
                }
                const float r=std::max(localRadius*scale*1.08f,0.15f);
                const Vec3 o{nearPoint.x-c.x,nearPoint.y-c.y,nearPoint.z-c.z};
                const float b=o.x*d.x+o.y*d.y+o.z*d.z, q=o.x*o.x+o.y*o.y+o.z*o.z-r*r, disc=b*b-q;
                if(disc<0)continue; const float t=-b-std::sqrt(disc); if(t>=0&&t<nearest){nearest=t;result=id;} }
            return result;
        }

        bool ProjectPoint(const Mat4& vp, const Vec3& p, const SSB::UI::Immediate::Float2& origin,
            const SSB::UI::Immediate::Float2& size, SSB::UI::Immediate::Float2& out)
        {
            const float x=vp.elements[0]*p.x+vp.elements[4]*p.y+vp.elements[8]*p.z+vp.elements[12];
            const float y=vp.elements[1]*p.x+vp.elements[5]*p.y+vp.elements[9]*p.z+vp.elements[13];
            const float w=vp.elements[3]*p.x+vp.elements[7]*p.y+vp.elements[11]*p.z+vp.elements[15];
            if(w<=0.0001f)return false;
            out={origin.x+(x/w+1.0f)*0.5f*size.x,origin.y+(1.0f-y/w)*0.5f*size.y};
            return true;
        }

        void DrawCameraGizmos(const EditorScene& scene, const Mat4& vp,
            const SSB::UI::Immediate::Float2& origin, const SSB::UI::Immediate::Float2& size, EntityID selected)
        {
            SSB::UI::DrawList* draw=SSB::UI::Immediate::GetWindowDrawList();
            for(EntityID id:scene.GetEntityOrder()) {
                const auto* e=scene.GetEntity(id);
                if(!e||!e->Active||!e->Camera.Enabled)continue;
                const float x=e->Transform.Rotation[0]*Pi/180.0f,y=e->Transform.Rotation[1]*Pi/180.0f,z=e->Transform.Rotation[2]*Pi/180.0f;
                const float cx=std::cos(x),sx=std::sin(x),cy=std::cos(y),sy=std::sin(y),cz=std::cos(z),sz=std::sin(z);
                auto world=[&](float lx,float ly,float lz){return Vec3{
                    e->Transform.Position[0]+(cz*cy*lx+(cz*sy*sx-sz*cx)*ly+(cz*sy*cx+sz*sx)*lz),
                    e->Transform.Position[1]+(sz*cy*lx+(sz*sy*sx+cz*cx)*ly+(sz*sy*cx-cz*sx)*lz),
                    e->Transform.Position[2]+(-sy*lx+cy*sx*ly+cy*cx*lz)};};
                const float nearZ=std::max(0.15f,e->Camera.NearPlane);
                const float farZ=std::max(nearZ+0.25f,std::min(e->Camera.FarPlane,8.0f));
                const float nearH=std::tan(e->Camera.FieldOfViewDegrees*Pi/360.0f)*nearZ;
                const float farH=std::tan(e->Camera.FieldOfViewDegrees*Pi/360.0f)*farZ;
                constexpr float aspect=1.6f;
                Vec3 corners[8]={world(-nearH*aspect,-nearH,-nearZ),world(nearH*aspect,-nearH,-nearZ),world(nearH*aspect,nearH,-nearZ),world(-nearH*aspect,nearH,-nearZ),world(-farH*aspect,-farH,-farZ),world(farH*aspect,-farH,-farZ),world(farH*aspect,farH,-farZ),world(-farH*aspect,farH,-farZ)};
                Vec3 pos{e->Transform.Position[0],e->Transform.Position[1],e->Transform.Position[2]};
                SSB::UI::Immediate::Float2 points[9]; bool valid=true;
                valid=ProjectPoint(vp,pos,origin,size,points[0]);
                for(int i=0;i<8;i++) valid=ProjectPoint(vp,corners[i],origin,size,points[i+1])&&valid;
                if(!valid)continue;
                const std::uint32_t color=(id==selected)?SSB_COLOR32(255,196,64,255):(e->Camera.Primary?SSB_COLOR32(100,220,255,230):SSB_COLOR32(100,170,220,180));
                for(int i=0;i<4;i++) {draw->AddLine(points[i+1],points[(i+1)%4+1],color,1.5f);draw->AddLine(points[i+1],points[i+5],color,1.5f);draw->AddLine(points[i+5],points[(i+1)%4+5],color,1.5f);draw->AddLine(points[0],points[i+1],color,1.5f);}
                draw->AddCircleFilled(points[0],4.0f,color);
                if(id==selected)draw->AddText(SSB::UI::Immediate::Float2(points[0].x+7,points[0].y+5),color,"CAMERA");
            }
            for(EntityID id:scene.GetEntityOrder()) {
                const auto* e=scene.GetEntity(id);
                if(!e||!e->Active||!e->Light.Enabled)continue;
                SSB::UI::Immediate::Float2 p{};
                if(!ProjectPoint(vp,{e->Transform.Position[0],e->Transform.Position[1],e->Transform.Position[2]},origin,size,p))continue;
                const std::uint32_t color=id==selected?SSB_COLOR32(255,220,80,255):
                    (e->Light.Type==EditorLightType::Directional?SSB_COLOR32(255,238,130,240):SSB_COLOR32(255,190,90,230));
                draw->AddCircle(p,8.0f,color,12,2.0f);
                draw->AddCircleFilled(p,3.0f,color);
                if(e->Light.Type==EditorLightType::Directional) {
                    for(int ray=0;ray<4;ray++) {const float a=ray*Pi*0.25f;draw->AddLine(SSB::UI::Immediate::Float2(p.x+std::cos(a)*10,p.y+std::sin(a)*10),SSB::UI::Immediate::Float2(p.x+std::cos(a)*15,p.y+std::sin(a)*15),color,1.5f);}
                }
                if(id==selected)draw->AddText(SSB::UI::Immediate::Float2(p.x+10,p.y+6),color,
                    e->Light.Type==EditorLightType::Directional?"SUN":e->Light.Type==EditorLightType::Spot?"SPOT":"POINT");
            }
        }

        std::uint32_t AxisColor(int axis)
        {
            switch (axis)
            {
            case 0:
                return SSB_COLOR32(235, 65, 65, 255);

            case 1:
                return SSB_COLOR32(80, 220, 100, 255);

            default:
                return SSB_COLOR32(75, 145, 255, 255);
            }
        }

        float DistanceToSegment(
            const SSB::UI::Immediate::Float2& point,
            const SSB::UI::Immediate::Float2& start,
            const SSB::UI::Immediate::Float2& end
        )
        {
            const float dx = end.x - start.x;
            const float dy = end.y - start.y;

            const float lengthSquared = dx * dx + dy * dy;

            if (lengthSquared <= 0.001f)
                return 100000.0f;

            float t =
                ((point.x - start.x) * dx +
                    (point.y - start.y) * dy) / lengthSquared;

            t = std::clamp(t, 0.0f, 1.0f);


            const float px = start.x + t * dx;
            const float py = start.y + t * dy;

            const float distanceX = point.x - px;
            const float distanceY = point.y - py;

            return std::sqrt(
                distanceX * distanceX +
                distanceY * distanceY
            );
        }
    }

    ViewportPanel::~ViewportPanel()
    {
        m_Renderer.Shutdown();
    }

    void ViewportPanel::DrawGizmo(
        EditorEntity& entity,

        const Mat4& viewProjection,
        const SSB::UI::Immediate::Float2& imagePosition,
        const SSB::UI::Immediate::Float2& imageSize
    )
    {
        const Vec3 objectPosition{
            entity.Transform.Position[0],
            entity.Transform.Position[1],
            entity.Transform.Position[2]
        };

        SSB::UI::Immediate::Float2 center{};

        if (!ProjectToScreen(
            viewProjection,
            objectPosition,
            imagePosition,
            imageSize,
            center))
        {
            return;

        }

        SSB::UI::DrawList* drawList = SSB::UI::Immediate::GetWindowDrawList();

        drawList->PushClipRect(
            imagePosition,
            SSB::UI::Immediate::Float2(
                imagePosition.x + imageSize.x,
                imagePosition.y + imageSize.y
            ),
            true
        );

        constexpr float AxisLength = 90.0f;

        const std::array<Vec3, 3> axes{
            Vec3{ 1.0f, 0.0f, 0.0f },
            Vec3{ 0.0f, 1.0f, 0.0f },
            Vec3{ 0.0f, 0.0f, 1.0f }
        };


        std::array<SSB::UI::Immediate::Float2, 3> endpoints{};

        for (int axis = 0; axis < 3; ++axis)
        {
            const Vec3 worldEnd =
                objectPosition + axes[axis] * 1.5f;

            SSB::UI::Immediate::Float2 projectedEnd{};

            if (!ProjectToScreen(
                viewProjection,
                worldEnd,
                imagePosition,
                imageSize,
                projectedEnd))
            {
                endpoints[axis] = center;
                continue;
            }

            const float dx = projectedEnd.x - center.x;
            const float dy = projectedEnd.y - center.y;
            const float length = std::sqrt(dx * dx + dy * dy);

            if (length > 0.001f)
            {
                endpoints[axis] = SSB::UI::Immediate::Float2(
                    center.x + dx / length * AxisLength,
                    center.y + dy / length * AxisLength
                );
            }
            else
            {
                endpoints[axis] = center;
            }
        }


        const SSB::UI::Immediate::Float2 mouse = SSB::UI::Immediate::GetIO().MousePos;

        // Sélection d'une poignée.
        if (!m_GizmoDragging &&
            m_Hovered &&
            SSB::UI::Immediate::IsMouseClicked(SSB::UI::Immediate::MouseButton::Left))
        {
            m_ActiveGizmoAxis = -1;

            if (m_GizmoOperation == GizmoOperation::Translate ||
                m_GizmoOperation == GizmoOperation::Scale)
            {
                float closestDistance = 14.0f;

                for (int axis = 0; axis < 3; ++axis)

                {
                    const float distance = DistanceToSegment(
                        mouse,
                        center,
                        endpoints[axis]
                    );

                    if (distance < closestDistance)
                    {
                        closestDistance = distance;
                        m_ActiveGizmoAxis = axis;
                    }
                }
            }
            else if (m_GizmoOperation == GizmoOperation::Rotate)
            {
                const float dx = mouse.x - center.x;
                const float dy = mouse.y -

                    center.y;

                const float radius = std::sqrt(dx * dx + dy * dy);

                const std::array<float, 3> ringRadii{
                    48.0f, 58.0f, 68.0f
                };

                float closestDistance = 12.0f;

                for (int axis = 0; axis < 3; ++axis)
                {
                    const float distance =
                        std::abs(radius - ringRadii[axis]);

                    if (distance < closestDistance)
                    {
                        closestDistance = distance;

                        m_ActiveGizmoAxis = axis;
                    }
                }
            }

            if (m_ActiveGizmoAxis >= 0)
            {
                m_GizmoDragging = true;
                m_DragStartMouse = mouse;

                for (int i = 0; i < 3; ++i)
                {
                    if (m_GizmoOperation == GizmoOperation::Translate)
                    {
                        m_InitialTransform[i] =
                            entity.Transform.Position[i];
                    }
                    else if (m_GizmoOperation == GizmoOperation::Rotate)
                    {

                        m_InitialTransform[i] =
                            entity.Transform.Rotation[i];
                    }
                    else
                    {
                        m_InitialTransform[i] =
                            entity.Transform.Scale[i];
                    }
                }

                if (m_GizmoOperation == GizmoOperation::Rotate)
                {
                    const float dx = mouse.x - center.x;
                    const float dy = mouse.y - center.y;

                    m_InitialRotationAngle = std::atan2(dy, dx);
                }

            }
        }

        // Manipulation pendant le glissement.
        if (m_GizmoDragging && m_ActiveGizmoAxis >= 0)
        {
            if (SSB::UI::Immediate::IsMouseDown(SSB::UI::Immediate::MouseButton::Left))
            {
                const int axis = m_ActiveGizmoAxis;

                if (m_GizmoOperation == GizmoOperation::Rotate)
                {
                    const float dx = mouse.x - center.x;
                    const float dy = mouse.y - center.y;


                    const float currentAngle = std::atan2(dy, dx);

                    float delta =
                        currentAngle - m_InitialRotationAngle;

                    while (delta > Pi)
                        delta -= 2.0f * Pi;

                    while (delta < -Pi)
                        delta += 2.0f * Pi;

                    entity.Transform.Rotation[axis] =
                        m_InitialTransform[axis] +
                        delta * RadiansToDegrees;
                }
                else
                {

                    const float mouseDeltaX =
                        mouse.x - m_DragStartMouse.x;

                    const float mouseDeltaY =
                        mouse.y - m_DragStartMouse.y;

                    const SSB::UI::Immediate::Float2 direction{
                        endpoints[axis].x - center.x,
                        endpoints[axis].y - center.y
                    };

                    const float length = std::sqrt(
                        direction.x * direction.x +
                        direction.y * direction.y
                    );

                    if (length > 0.001f)
                    {
                        const float normalizedX =

                            direction.x / length;
                        const float normalizedY = direction.y / length;

                        const float projectedDelta =
                            mouseDeltaX * normalizedX +
                            mouseDeltaY * normalizedY;

                        const float worldDelta =
                            projectedDelta / AxisLength * 1.5f;

                        if (m_GizmoOperation == GizmoOperation::Translate)
                        {
                            entity.Transform.Position[axis] =
                                m_InitialTransform[axis] + worldDelta;

                        }
                        else
                        {
                            entity.Transform.Scale[axis] =
                                std::max(
                                    0.01f,
                                    m_InitialTransform[axis] + worldDelta
                                );
                        }
                    }
                }
            }
            else
            {
                m_GizmoDragging = false;
                m_ActiveGizmoAxis = -1;
            }
        }

        // Dessin des poignées.
        if (m_GizmoOperation == GizmoOperation::Translate)
        {
            for (int axis = 0; axis < 3; ++axis)
            {
                const std::uint32_t color = AxisColor(axis);
                const SSB::UI::Immediate::Float2 end = endpoints[axis];

                drawList->AddLine(center, end, color, 3.0f);

                const float dx = end.x - center.x;
                const float dy = end.y - center.y;
                const float length = std::sqrt(dx * dx + dy * dy);

                if (length > 0.001f)
                {

                    const float nx = dx / length;
                    const float ny = dy / length;

                    drawList->AddTriangleFilled(
                        end,
                        SSB::UI::Immediate::Float2(
                            end.x - nx * 13.0f - ny * 6.0f,
                            end.y - ny * 13.0f + nx * 6.0f
                        ),
                        SSB::UI::Immediate::Float2(
                            end.x - nx * 13.0f + ny * 6.0f,
                            end.y - ny * 13.0f - nx * 6.0f
                        ),
                        color
                    );
                }

                const char* label =
                    axis == 0 ? "X" :
                    axis == 1 ? "Y" : "Z";


                drawList->AddText(
                    SSB::UI::Immediate::Float2(end.x + 5.0f, end.y - 8.0f),
                    color,
                    label
                );
            }
        }
        else if (m_GizmoOperation == GizmoOperation::Rotate)
        {
            drawList->AddCircle(
                center, 48.0f, AxisColor(0), 64, 3.0f
            );

            drawList->AddCircle(
                center, 58.0f, AxisColor(1), 64, 3.0f
            );

            drawList->AddCircle(

                center, 68.0f, AxisColor(2), 64, 3.0f
            );
        }
        else if (m_GizmoOperation == GizmoOperation::Scale)
        {
            for (int axis = 0; axis < 3; ++axis)
            {
                const SSB::UI::Immediate::Float2 end = endpoints[axis];
                const std::uint32_t color = AxisColor(axis);

                drawList->AddLine(center, end, color, 3.0f);

                drawList->AddRectFilled(
                    SSB::UI::Immediate::Float2(end.x - 6.0f, end.y - 6.0f),
                    SSB::UI::Immediate::Float2(end.x + 6.0f, end.y + 6.0f),

                    color
                );
            }
        }

        drawList->AddCircleFilled(
            center,
            5.0f,
            SSB_COLOR32(255, 255, 255, 255)
        );

        drawList->PopClipRect();
    }

    void ViewportPanel::OnSSBUIRender(EditorContext& context)
    {
        if (!m_IsOpen)
            return;

        if (SSB::UI::Immediate::Begin("Viewport", &m_IsOpen,
            SSB::UI::Immediate::WindowNoScrollWithMouse | SSB::UI::Immediate::WindowNoScrollbar))
        {
            const SSB::UI::Immediate::Float2 availableSize =
                SSB::UI::Immediate::GetContentRegionAvail();

            constexpr float toolColumnWidth = 92.0f;
            m_Width = std::max(availableSize.x - toolColumnWidth - SSB::UI::Immediate::GetStyle().ItemSpacing.x, 1.0f);
            m_Height = std::max(availableSize.y, 1.0f);

            const int width = static_cast<int>(m_Width);
            const int height = static_cast<int>(m_Height);

            const SSB::UI::Immediate::Float2 imageSize(
                static_cast<float>(width),
                static_cast<float>(height)
            );

            m_Focused = SSB::UI::Immediate::IsWindowFocused();
            const SSB::UI::Immediate::Float2 viewportImageOrigin =
                SSB::UI::Immediate::GetCursorScreenPos();
            const SSB::UI::Immediate::Float2 pointer =
                SSB::UI::Immediate::GetIO().MousePos;
            m_Hovered = pointer.x >= viewportImageOrigin.x &&
                pointer.y >= viewportImageOrigin.y &&
                pointer.x <= viewportImageOrigin.x + imageSize.x &&
                pointer.y <= viewportImageOrigin.y + imageSize.y;

            m_Input.Process(m_Camera, m_Hovered, m_Focused);

            // Sélection du mode de manipulation.
            if (m_Hovered &&
                m_Focused &&
                !SSB::UI::Immediate::GetIO().WantTextInput)
            {
                if (SSB::UI::Immediate::IsKeyPressed(SSB::UI::Immediate::Key::W))
                {
                    m_GizmoOperation = GizmoOperation::Translate;
                    m_GizmoVisible = context.GetEntitySelection().HasSelection();
                }


                if (SSB::UI::Immediate::IsKeyPressed(SSB::UI::Immediate::Key::E))
                {
                    m_GizmoOperation = GizmoOperation::Rotate;
                    m_GizmoVisible = context.GetEntitySelection().HasSelection();
                }

                if (SSB::UI::Immediate::IsKeyPressed(SSB::UI::Immediate::Key::R))
                {
                    m_GizmoOperation = GizmoOperation::Scale;
                    m_GizmoVisible = context.GetEntitySelection().HasSelection();
                }
                if (SSB::UI::Immediate::IsKeyPressed(SSB::UI::Immediate::Key::Q)) m_GizmoVisible = false;
            }

            if (!m_Framebuffer.IsValid())
            {
                m_Framebuffer.Initialize(width,

                    height);
            }
            else
            {
                m_Framebuffer.Resize(width, height);
            }

            if (m_Framebuffer.IsValid())
            {
                m_Camera.SetAspectRatio(
                    static_cast<float>(width) /
                    static_cast<float>(height)
                );

                const Mat4 view = m_Camera.GetViewMatrix();
                const Mat4 projection = m_Camera.GetProjectionMatrix();

                const Mat4 viewProjection =

                    MultiplyMatrices(projection, view);

                Mat4 inverseViewProjection{};

                const bool inverseValid =
                    InvertMatrix(
                        viewProjection,
                        inverseViewProjection
                    );

                if (!m_Renderer.IsInitialized())
                    m_Renderer.Initialize();

                m_Framebuffer.Bind();

                glViewport(0, 0, width, height);

                glEnable(GL_DEPTH_TEST);
                glDepthFunc(GL_LESS);
                glDepthMask(GL_TRUE);


                glClearColor(0.12f, 0.14f, 0.18f, 1.0f);

                glClear(
                    GL_COLOR_BUFFER_BIT |
                    GL_DEPTH_BUFFER_BIT |
                    GL_STENCIL_BUFFER_BIT
                );

                EditorEntity* selectedEntity = nullptr;

                if (context.GetEntitySelection().HasSelection())
                {
                    const EntityID selectedID =
                        context.GetEntitySelection().GetSelectedEntity();


                    selectedEntity =
                        context.GetScene().GetEntity(selectedID);
                }

                if (m_Renderer.IsInitialized() && inverseValid)
                {
                    const Vec3& cameraPosition =
                        m_Camera.GetPosition();

                    const std::array<float, 3> cameraPositionArray{
                        cameraPosition.x,
                        cameraPosition.y,
                        cameraPosition.z
                    };

                    m_Renderer.RenderScene(
                        viewProjection.elements,
                        inverseViewProjection.elements,
                        cameraPositionArray.data(),
                        GetElapsedTime(),
                        context.GetScene(),
                        context.GetDebugSettings().ShowPhysicsColliders);
                }

                m_Framebuffer.Unbind();

                SSB::UI::Immediate::Image(
                    (SSB::UI::Immediate::TextureId)(intptr_t)m_Framebuffer.GetColorAttachment(),
                    imageSize,
                    SSB::UI::Immediate::Float2(0.0f, 1.0f),
                    SSB::UI::Immediate::Float2(1.0f, 0.0f)
                );
                const SSB::UI::Immediate::Float2 imagePosition = SSB::UI::Immediate::GetItemRectMin();
                const bool imageHovered = SSB::UI::Immediate::IsItemHovered();
                m_Hovered = imageHovered;
                const EntityID cameraSelection = context.GetEntitySelection().HasSelection()
                    ? context.GetEntitySelection().GetSelectedEntity() : 0;
                SSB::UI::Immediate::GetWindowDrawList()->PushClipRect(imagePosition,
                    SSB::UI::Immediate::Float2(imagePosition.x + imageSize.x, imagePosition.y + imageSize.y), true);
                DrawCameraGizmos(context.GetScene(), viewProjection, imagePosition,
                    imageSize, cameraSelection);
                SSB::UI::Immediate::GetWindowDrawList()->PopClipRect();
                SSB::UI::Immediate::SameLine();
                SSB::UI::Immediate::BeginChild("TransformTools", SSB::UI::Immediate::Float2(toolColumnWidth, imageSize.y), true);
                SSB::UI::Immediate::TextUnformatted("TOOLS"); SSB::UI::Immediate::Separator();
                const bool hasSelection = context.GetEntitySelection().HasSelection();
                if (SSB::UI::Immediate::Selectable("Select", false)) m_GizmoVisible = false;
                if (SSB::UI::Immediate::Selectable("Move [W]", m_GizmoOperation == GizmoOperation::Translate)) { m_GizmoOperation = GizmoOperation::Translate; m_GizmoVisible = hasSelection; }
                if (SSB::UI::Immediate::Selectable("Rotate [E]", m_GizmoOperation == GizmoOperation::Rotate)) { m_GizmoOperation = GizmoOperation::Rotate; m_GizmoVisible = hasSelection; }
                if (SSB::UI::Immediate::Selectable("Scale [R]", m_GizmoOperation == GizmoOperation::Scale)) { m_GizmoOperation = GizmoOperation::Scale; m_GizmoVisible = hasSelection; }
                if (SSB::UI::Immediate::Button("Hide [Q]", SSB::UI::Immediate::Float2(-1, 0))) m_GizmoVisible = false;
                SSB::UI::Immediate::Separator(); SSB::UI::Immediate::TextDisabled("Click object\nto select");
                SSB::UI::Immediate::EndChild();

                if (imageHovered && SSB::UI::Immediate::IsMouseClicked(SSB::UI::Immediate::MouseButton::Left) &&
                    !m_GizmoDragging && inverseValid)
                {
                    const EntityID picked = PickEntity(context.GetScene(), inverseViewProjection,
                        SSB::UI::Immediate::GetIO().MousePos, imagePosition, imageSize);
                    if (picked) {
                        context.GetEntitySelection().Select(context.GetScene(), picked);
                        if (const auto* entity = context.GetScene().GetEntity(picked)) context.SetSelectedPath(entity->Name);
                        m_GizmoVisible = true;
                    } else { context.ClearSelection(); m_GizmoVisible = false; }
                }
                selectedEntity = context.GetEntitySelection().HasSelection()
                    ? context.GetScene().GetEntity(context.GetEntitySelection().GetSelectedEntity()) : nullptr;


                // The selected object exposes its active transform gizmo.
                if (m_GizmoVisible &&
                    selectedEntity &&
                    inverseValid)
                {
                    DrawGizmo(
                        *selectedEntity,
                        viewProjection,
                        imagePosition,
                        imageSize
                    );

                    const char* modeName =
                        m_GizmoOperation == GizmoOperation::Translate
                        ? "TRANSLATE (W)" :
                        m_GizmoOperation == GizmoOperation::Rotate
                        ? "ROTATE (E)" :

                        "SCALE (R)";

                    SSB::UI::Immediate::SetCursorScreenPos(
                        SSB::UI::Immediate::Float2(
                            imagePosition.x + 12.0f,
                            imagePosition.y + 12.0f
                        )
                    );

                    SSB::UI::Immediate::TextColored(
                        SSB::UI::Immediate::Float4(1.0f, 0.85f, 0.25f, 1.0f),
                        "%s",
                        modeName
                    );
                }
            }
            else
            {
                SSB::UI::Immediate::TextColored(
                    SSB::UI::Immediate::Float4(1.0f, 0.3f, 0.3f, 1.0f),

                    "Framebuffer initialization failed."
                );
            }

            if (m_Focused)
                context.SetStatusMessage("Scene Viewport focused.");
        }

        SSB::UI::Immediate::End();
    }

    float ViewportPanel::GetWidth() const noexcept
    {
        return m_Width;
    }

    float ViewportPanel::GetHeight() const

        noexcept
    {
        return m_Height;
    }

    bool ViewportPanel::IsFocused() const noexcept
    {
        return m_Focused;
    }

    bool ViewportPanel::IsHovered() const noexcept
    {
        return m_Hovered;
    }
}

