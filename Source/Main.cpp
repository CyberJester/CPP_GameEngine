#include <Windows.h>
#include "Window.h"
#include "Engine.h"

// Application Entry Point
int WINAPI wWinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    PWSTR,
    int nCmdShow)
{
    Engine engine;

    if (!engine.Initialize(hInstance, nCmdShow))
    {
        MessageBoxW(
            nullptr,
            L"GameStudio could not initialize.",
            L"GameStudio Engine",
            MB_OK | MB_ICONERROR);

        return -1;
    }

    engine.Run();

    engine.Shutdown();
    //while (window.ProcessMessages())
    //{
    //    // Update will go here.

    //    // Draw will go here.

    //    Sleep(1);
    //}

    return 0;
}
