#pragma once
#include <Windows.h>
#include <d2d1.h>
#include <guiddef.h>
#include "Color.h"

class RenderTarget
{

public:
	RenderTarget();
    ~RenderTarget();

    bool Initialize(
        ID2D1Factory* factory,
        HWND hwnd);

    void BeginDraw();
    HRESULT EndDraw();
    void Clear(Color color);
    void Shutdown();
    void SetVisible(bool visible);
    bool IsVisible() const;
    GUID GetID();

private:
    GUID m_id = {};
    ID2D1Factory* m_factory = nullptr;
    ID2D1HwndRenderTarget* m_renderTarget = nullptr;
    bool m_IsVisible = true;
    UINT m_width = 0;
    UINT m_height = 0;
};

