#include "EditorStatusBar.h"

#include <SSB/UI/Immediate.h>

namespace SSB::Editor
{
    void EditorStatusBar::Render(const EditorContext& context)
    {
        SSB::UI::Immediate::WindowFlags flags =
            SSB::UI::Immediate::WindowNoScrollbar |
            SSB::UI::Immediate::WindowNoScrollWithMouse |
            SSB::UI::Immediate::WindowNoTitleBar |
            SSB::UI::Immediate::WindowNoResize |
            SSB::UI::Immediate::WindowNoMove;

        const SSB::UI::Immediate::Viewport* viewport = SSB::UI::Immediate::GetMainViewport();

        const float height = 25.0f;

        SSB::UI::Immediate::SetNextWindowPos(
            SSB::UI::Immediate::Float2(
                viewport->Pos.x,
                viewport->Pos.y + viewport->Size.y - height
            )
        );

        SSB::UI::Immediate::SetNextWindowSize(
            SSB::UI::Immediate::Float2(viewport->Size.x, height)
        );

        if (SSB::UI::Immediate::Begin("##EditorStatusBar", nullptr, flags))
        {
            SSB::UI::Immediate::TextUnformatted(
                context.GetStatusMessage().data()
            );


            SSB::UI::Immediate::SameLine();

            const char* state = "Edit";

            switch (context.GetPlayState())
            {
            case EditorPlayState::Edit:
                state = "Edit";
                break;

            case EditorPlayState::Playing:
                state = "Playing";
                break;

            case EditorPlayState::Paused:
                state = "Paused";
                break;
            }

            const float textWidth =

                SSB::UI::Immediate::CalcTextSize(state).x;

            SSB::UI::Immediate::SetCursorPosX(
                SSB::UI::Immediate::GetWindowWidth() - textWidth - 15.0f
            );

            SSB::UI::Immediate::TextUnformatted(state);
        }

        SSB::UI::Immediate::End();
    }
}
