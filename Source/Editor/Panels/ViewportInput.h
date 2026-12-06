#pragma once

namespace SSB::Editor
{
    class EditorCamera;

    class ViewportInput
    {
    public:
        ViewportInput() = default;
        ~ViewportInput() = default;

        ViewportInput(const ViewportInput&) = delete;
        ViewportInput& operator=(const ViewportInput&) = delete;

        void Process(EditorCamera& camera, bool viewportHovered,bool viewportFocused);

    private:
        float m_RotationSensitivity = 0.25f;
        float m_ZoomSensitivity = 0.5f;

        float m_MovementSpeed = 5.0f;
    };
}
