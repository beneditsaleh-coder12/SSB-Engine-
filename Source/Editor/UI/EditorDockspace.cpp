#include "EditorDockspace.h"

#include <SSB/UI/Immediate.h>

namespace SSB::Editor
{
    void EditorDockspace::Render()
    {
        SSB::UI::Immediate::Viewport* viewport = SSB::UI::Immediate::GetMainViewport();

        SSB::UI::Immediate::DockSpaceOverViewport(viewport);
    }

}
