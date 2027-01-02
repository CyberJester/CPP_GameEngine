#include "WindowManager.h"
#include "Window.h"

WindowManager::WindowManager()
{

}

WindowManager::~WindowManager()
{

}

bool WindowManager::Initialize(HINSTANCE hInstance)
{
    return true;
}


bool WindowManager::CreateStudioWindow(int width, int height, WindowStyle style, int x, int y, Color backColor)
{
    Window* window = new Window(width, height, style, x, y, backColor);
    // Do something with the created window, e.g., store it in a list or map
    return true;
}
void DestroyStudioWindow(GUID id)
{
    // Implementation for destroying the studio window
}
bool ShowStudioWindow(GUID id)
{
    // Implementation for showing the studio window
    return true;
}
Window* WindowManager::GetStudioWindow(GUID id)
{
	// Implementation for retrieving the studio window
    auto it = m_windows.find(id);
    if (it == m_windows.end())
        return nullptr;

    return it->second.get();
}
bool WindowManager::SetStudioWindowPosition(GUID id, int x, int y)
{
    Window* window = GetStudioWindow(id);

    if (window == nullptr)
        return false;

    window->SetPosition(x, y);

    return true;
}