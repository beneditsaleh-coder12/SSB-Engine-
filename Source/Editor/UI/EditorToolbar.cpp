#include "EditorToolbar.h"

#include <SSB/UI/Immediate.h>

namespace SSB::Editor
{
    void EditorToolbar::Render(EditorContext& context)
    {

        const SSB::UI::Immediate::WindowFlags flags =
            SSB::UI::Immediate::WindowNoTitleBar |
            SSB::UI::Immediate::WindowNoResize |
            SSB::UI::Immediate::WindowNoMove |
            SSB::UI::Immediate::WindowNoDocking |
            SSB::UI::Immediate::WindowNoScrollbar |
            SSB::UI::Immediate::WindowNoScrollWithMouse;

        if (SSB::UI::Immediate::Begin("Toolbar", nullptr, flags))
        {
            constexpr float buttonWidth = 70.0f;

            const float availableWidth =
                SSB::UI::Immediate::GetContentRegionAvail().x;

            const float totalWidth = buttonWidth * 3.0f + 16.0f;

            SSB::UI::Immediate::SetCursorPosX(
                SSB::UI::Immediate::GetCursorPosX() +
                (availableWidth - totalWidth) * 0.5f
            );

            const EditorPlayState state = context.GetPlayState();

            if (state == EditorPlayState::Edit)
            {
                if (SSB::UI::Immediate::Button("Play", SSB::UI::Immediate::Float2(buttonWidth, 0.0f)))
                    context.StartRuntime();
            }
            else
            {
                if (SSB::UI::Immediate::Button("Stop", SSB::UI::Immediate::Float2(buttonWidth, 0.0f)))
                    context.StopRuntime();
            }

            SSB::UI::Immediate::SameLine();

            if (state == EditorPlayState::Playing)
            {
                if (SSB::UI::Immediate::Button("Pause",

                    SSB::UI::Immediate::Float2(buttonWidth, 0.0f)))
                    context.SetPlayState(EditorPlayState::Paused);
            }
            else if (state == EditorPlayState::Paused)
            {
                if (SSB::UI::Immediate::Button("Resume", SSB::UI::Immediate::Float2(buttonWidth, 0.0f)))
                    context.SetPlayState(EditorPlayState::Playing);
            }
            else
            {
                SSB::UI::Immediate::BeginDisabled();
                SSB::UI::Immediate::Button("Pause", SSB::UI::Immediate::Float2(buttonWidth, 0.0f));
                SSB::UI::Immediate::EndDisabled();
            }


            SSB::UI::Immediate::SameLine();

            const bool canStep =
                state == EditorPlayState::Paused &&
                context.GetRuntime() != nullptr;

            if (!canStep)
                SSB::UI::Immediate::BeginDisabled();

            if (SSB::UI::Immediate::Button("Step", SSB::UI::Immediate::Float2(buttonWidth, 0.0f)))
            {
                context.GetRuntime()->Tick(1.0f / 60.0f);
                context.SetStatusMessage("One runtime frame executed.");
            }

            if (!canStep)

                SSB::UI::Immediate::EndDisabled();
        }

        SSB::UI::Immediate::End();
    }
}
