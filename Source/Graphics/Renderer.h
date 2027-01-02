#pragma once

#include <Windows.h>
#include <d2d1.h>
#include "Color.h"
#include <vector>
#include <memory>
#include <utility>
#include "RenderTarget.h"

class Renderer
{
public:
    Renderer();
    ~Renderer();

    bool Initialize();
    GUID CreateRenderTarget(HWND hwnd);
    bool SetActiveRenderTarget(GUID id);
    RenderTarget* GetRenderTarget(GUID id);
    void Clear(Color color);
    void BeginDraw();
    void EndDraw();
    void Shutdown();

private:
    ID2D1Factory* m_factory = nullptr;
    std::vector<std::unique_ptr<RenderTarget>> m_renderTargets;
    RenderTarget* m_activeRenderTarget = nullptr;
};