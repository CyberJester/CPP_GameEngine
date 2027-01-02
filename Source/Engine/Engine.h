#pragma once

#include "Window.h"
#include "GameTimer.h"
#include "Renderer.h"
#include "Color.h"
#include "Types.h"
#include <cstdint>

enum class FrameRate
{
    FPS24,
    FPS30,
    FPS60,
    FPSMAX
};


class Engine
{
public:
    Engine();
    ~Engine();

    bool Initialize(HINSTANCE hInstance, int nCmdShow);
    void Run();
    void Shutdown();
    void SetTargetFPS(FrameRate FPStarget);
    FrameRate GetFPS();
    void Update();
    void Render();

private:

    double m_debugElapsed = 0.0;

    uint64_t m_frameCount = 0;
    int64_t m_frequency = 0;

    int64_t m_nextFrameTime = 0;
    int64_t m_targetFrameInterval = 0;

    Window m_window;
    bool m_isRunning = false;

    GameTimer m_timer;
    FrameRate m_targetFPS = FrameRate::FPS60;

    Renderer m_renderer;
};

