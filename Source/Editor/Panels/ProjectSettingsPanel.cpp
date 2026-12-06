#include "ProjectSettingsPanel.h"

#include "../Core/EditorContext.h"

#include <SSB/UI/Immediate.h>

namespace SSB::Editor
{
    void ProjectSettingsPanel::OnSSBUIRender(EditorContext& context)
    {
        if (!m_IsOpen)
            return;

        if (SSB::UI::Immediate::Begin("Project Settings", &m_IsOpen))
        {

            SSB::UI::Immediate::Text("General Settings");

            SSB::UI::Immediate::Separator();

            SSB::UI::Immediate::InputText(
                "Project Name",
                m_ProjectName,
                sizeof(m_ProjectName)
            );

            SSB::UI::Immediate::InputText(
                "Company",
                m_CompanyName,
                sizeof(m_CompanyName)
            );

            SSB::UI::Immediate::Separator();

            SSB::UI::Immediate::Text(
                "Project Directory: %s",
                context.GetProjectRoot().empty()

                ? "No project"
                : context.GetProjectRoot().string().c_str()
            );

            SSB::UI::Immediate::TextDisabled(
                "Persistent project configuration will be connected to ProjectSerializer."
            );
        }

        SSB::UI::Immediate::End();
    }
}
