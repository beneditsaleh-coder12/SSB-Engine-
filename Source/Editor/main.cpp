#include "Core/EditorApplication.h"

#define SDL_MAIN_HANDLED
#include <SDL3/SDL_main.h>
#include <SDL3/SDL.h>

#include <exception>

#ifdef _WIN32
#include <windows.h>
#endif

namespace
{
    void ShowStartupError(const char* message)
    {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SSB Engine", message, nullptr);
    }
}

int SDLCALL RunSSBEditor(int, char**)
{

    try
    {
        SSB::Editor::EditorConfig config;

        SSB::Editor::EditorApplication application(config);

        if (!application.Initialize())
        {
            ShowStartupError("Failed to initialize SSB Editor. See the editor log for details.");
            return -1;

        }

        application.Run();
        application.Shutdown();

        return 0;
    }
    catch (const std::exception& exception)
    {
        ShowStartupError(exception.what());

        return -1;
    }
    catch (...)
    {
        ShowStartupError("SSB Editor encountered an unknown error.");
        return -1;
    }
}

#ifdef _WIN32
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    return SDL_RunApp(__argc, __argv, RunSSBEditor, nullptr);
}
#else
int main(int argc, char** argv)
{
    return RunSSBEditor(argc, argv);
}
#endif
