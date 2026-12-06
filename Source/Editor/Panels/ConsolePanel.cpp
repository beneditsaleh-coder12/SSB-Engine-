#include "ConsolePanel.h"

#include "../Core/EditorContext.h"

#include <SSB/UI/Immediate.h>

namespace SSB::Editor
{
    void ConsolePanel::OnSSBUIRender(EditorContext& context)
    {
        if (!m_IsOpen)
            return;

        if (SSB::UI::Immediate::Begin("Console", &m_IsOpen))
        {
            if (SSB::UI::Immediate::Button("Clear"))

                context.ClearLogs();

            SSB::UI::Immediate::Separator();

            for (const EditorLogEntry& entry : context.GetLogs())
            {
                switch (entry.Level)
                {
                case EditorLogLevel::Info:
                    SSB::UI::Immediate::TextColored(
                        SSB::UI::Immediate::Float4(0.75f, 0.85f, 1.0f, 1.0f),"[INFO] %s",entry.Message.c_str());
                    break;

                case EditorLogLevel::Warning:
                    SSB::UI::Immediate::TextColored(
                        SSB::UI::Immediate::Float4(1.0f, 0.80f, 0.30f,1.0f),"[WARNING] %s",entry.Message.c_str());
                    break;

                case EditorLogLevel::Error:
                    SSB::UI::Immediate::TextColored(
                        SSB::UI::Immediate::Float4(1.0f, 0.35f, 0.35f, 1.0f),"[ERROR] %s",entry.Message.c_str());
                    break;
                }
            }

            if (SSB::UI::Immediate::GetScrollY() >= SSB::UI::Immediate::GetScrollMaxY())
                SSB::UI::Immediate::SetScrollHereY(1.0f);
        }


        SSB::UI::Immediate::End();
    }
}
