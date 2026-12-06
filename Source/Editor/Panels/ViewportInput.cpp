#include "ViewportInput.h"

#include "../Renderer/EditorCamera.h"

#include <SSB/UI/Immediate.h>

#include <cmath>

namespace SSB::Editor
{
    void ViewportInput::Process(
        EditorCamera& camera,
        bool viewportHovered,
        bool viewportFocused)
    {
        SSB::UI::Immediate::IO& io = SSB::UI::Immediate::GetIO();

        // Rotation avec le bouton droit.
        if (viewportHovered &&


            SSB::UI::Immediate::IsMouseDragging(SSB::UI::Immediate::MouseButton::Right))
        {
            const SSB::UI::Immediate::Float2 delta = io.MouseDelta;

            camera.Rotate(
                delta.x * m_RotationSensitivity,
                -delta.y * m_RotationSensitivity
            );
        }

        // Zoom avec la molette.
        if (viewportHovered && io.MouseWheel != 0.0f)
        {
            camera.Zoom(io.MouseWheel * m_ZoomSensitivity);
        }

        // Déplacement uniquement lorsque le Viewport est actif.

        if (!viewportFocused)
            return;

        const Vec3 position = camera.GetPosition();
        const Vec3 target = camera.GetTarget();

        float forwardX = target.x - position.x;
        float forwardZ = target.z - position.z;

        const float forwardLength =
            std::sqrt(forwardX * forwardX + forwardZ * forwardZ);

        if (forwardLength < 0.0001f)
            return;

        forwardX /= forwardLength;
        forwardZ /= forwardLength;

        // Vecteur droit horizontal.
        const float rightX = -forwardZ;
        const float rightZ = forwardX;

        float moveX = 0.0f;
        float moveZ = 0.0f;

        if (SSB::UI::Immediate::IsKeyDown(SSB::UI::Immediate::Key::W))
        {
            moveX += forwardX;
            moveZ += forwardZ;
        }

        if (SSB::UI::Immediate::IsKeyDown(SSB::UI::Immediate::Key::S))
        {
            moveX -= forwardX;
            moveZ -= forwardZ;
        }

        if (SSB::UI::Immediate::IsKeyDown(SSB::UI::Immediate::Key::D))
        {

            moveX += rightX;
            moveZ += rightZ;
        }

        if (SSB::UI::Immediate::IsKeyDown(SSB::UI::Immediate::Key::A))
        {
            moveX -= rightX;
            moveZ -= rightZ;
        }

        const float moveLength =
            std::sqrt(moveX * moveX + moveZ * moveZ);

        if (moveLength < 0.0001f)
            return;

        const float distance =
            m_MovementSpeed * io.DeltaTime;

        moveX = (moveX / moveLength) *

            distance;
        moveZ = (moveZ / moveLength) * distance;

        const Vec3 movement{ moveX, 0.0f, moveZ };

        camera.SetPosition({
            position.x + movement.x,
            position.y + movement.y,
            position.z + movement.z
            });

        camera.SetTarget({
            target.x + movement.x,
            target.y + movement.y,
            target.z + movement.z
            });
    }
}

