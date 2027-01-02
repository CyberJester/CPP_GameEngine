#pragma once

#include "Window.h"
#include <map>
#include <memory>

// GUID comparison for std::map
struct GUIDCompare
{
    bool operator()(const GUID& a, const GUID& b) const
    {
        if (a.Data1 != b.Data1) return a.Data1 < b.Data1;
        if (a.Data2 != b.Data2) return a.Data2 < b.Data2;
        if (a.Data3 != b.Data3) return a.Data3 < b.Data3;

        for (int i = 0; i < 8; ++i)
        {
            if (a.Data4[i] != b.Data4[i])
                return a.Data4[i] < b.Data4[i];
        }

        return false;
    }
};

class WindowManager
{
public:


	// Public methods
	WindowManager();
	~WindowManager();

    bool Initialize(HINSTANCE hInstance);

	bool CreateStudioWindow(int width, int height, WindowStyle style, int x, int y, Color backColor);
	void DestroyStudioWindow(GUID id);
	bool ShowStudioWindow(GUID id);
	Window* GetStudioWindow(GUID id);
	bool SetStudioWindowPosition(GUID id, int x, int y);

private:
    std::map<GUID, std::unique_ptr<Window>, GUIDCompare> m_windows;
    Window* m_CurrentWindow = nullptr;
};

