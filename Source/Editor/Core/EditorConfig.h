#pragma once

#include <string>

namespace SSB::Editor
{
    struct EditorConfig
    {
        std::string WindowTitle = "SSB Editor";

        int WindowWidth = 1600;
        int WindowHeight = 900;

        bool VSync = true;
        bool Resizable = true;
        bool StartMaximized = false;

        int OpenGLMajorVersion = 4;
        int OpenGLMinorVersion = 5;
    };
}
