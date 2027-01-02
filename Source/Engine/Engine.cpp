#include <cwchar>
#include "Engine.h"

// Constructor
Engine::Engine()
{}

// Destructor
Engine::~Engine()
{}

bool Engine::Initialize(HINSTANCE hInstance, int nCmdShow)
{
    LARGE_INTEGER frequency;

    // intialize the Window
    if (!m_window.Initialize(hInstance, nCmdShow))
    {
        return false;
    }

    // intialize the Renderer
    if (!m_renderer.Initialize())
    {
        return false;
    }

    // create the RenderTarget
    GUID mainTarget = m_renderer.CreateRenderTarget(
        m_window.GetHandle());
    if (!m_renderer.SetActiveRenderTarget(mainTarget))
    {
        return false;
    }
    //
    // Test RenderTarget lookup.
    RenderTarget* target = m_renderer.GetRenderTarget(mainTarget);

    if (target == nullptr)
    {
        MessageBoxW(
            nullptr,
            L"RenderTarget lookup failed!",
            L"Graphics Test",
            MB_OK | MB_ICONERROR);

        return false;
    }

    //MessageBoxW(
    //    nullptr,
    //    L"RenderTarget successfully retrieved!",
    //    L"Graphics Test",
    //    MB_OK | MB_ICONINFORMATION);
    //
    if (InlineIsEqualGUID(mainTarget, GUID{}))
    {
        return false;
    }

    // Initialize the high-resolution game timer.
    if (m_timer.Initialize() != 0)
    {
        return false;
    }

    // Establish the initial timing baseline.
    if (!m_timer.Reset())
    {
        return false;
    }
    if (!QueryPerformanceFrequency(&frequency))
    {
        return false;
    }

    m_frequency = frequency.QuadPart;
    // Establish the default frame rate.
    SetTargetFPS(m_targetFPS);

	return true;
}

void Engine::Run()
{
    m_isRunning = true;

    LARGE_INTEGER currentTime;
    QueryPerformanceCounter(&currentTime);

    m_nextFrameTime = currentTime.QuadPart + m_targetFrameInterval;

    while (m_isRunning)
    {
        // Process Windows messages.
        if (!m_window.ProcessMessages())
        {
            m_isRunning = false;
            break;
        }

        // Check whether the next frame is due.
        // If not, wait briefly.
        if (m_targetFrameInterval > 0)
        {
            LARGE_INTEGER currentTime;
            QueryPerformanceCounter(&currentTime);

            if (currentTime.QuadPart < m_nextFrameTime)
            {
                Sleep(1);
                continue;
            }

            m_nextFrameTime += m_targetFrameInterval;
            // If we missed the next deadline, resynchronize.
            if (m_nextFrameTime <= currentTime.QuadPart)
            {
                m_nextFrameTime = currentTime.QuadPart + m_targetFrameInterval;
            }
        }        
        // Update frame timing.
        m_timer.Tick();

        // Update game objects.
        Update();
        // Render frame.
        Render();
        // Update diagnostic measurements.
        m_frameCount++;
        m_debugElapsed += m_timer.GetDeltaTime();

        // Report performance approximately once per second.
        if (m_debugElapsed >= 1.0)
        {
            double measuredFPS = m_frameCount / m_debugElapsed;

            wchar_t debugText[128];

            swprintf_s(
                debugText,
                L"Frames: %llu | FPS: %.0f | Delta: %.6f\n",
                static_cast<unsigned long long>(m_frameCount),
                measuredFPS,
                m_timer.GetDeltaTime());

            OutputDebugStringW(debugText);

            m_frameCount = 0;
            m_debugElapsed = 0.0;
        }
    }
}

void Engine::SetTargetFPS(FrameRate FPStarget)
{
    m_targetFPS = FPStarget;

    switch (m_targetFPS)
    {
    case FrameRate::FPS24:
        m_targetFrameInterval = m_frequency / 24;
        break;

    case FrameRate::FPS30:
        m_targetFrameInterval = m_frequency / 30;
        break;

    case FrameRate::FPS60:
        m_targetFrameInterval = m_frequency / 60;
        break;

    case FrameRate::FPSMAX:
        m_targetFrameInterval = 0;
        break;
    }
}

FrameRate Engine::GetFPS()
{
    return m_targetFPS;
}

void Engine::Update()
{

}

void Engine::Render()
{
    //Clear(Color color)
    m_renderer.BeginDraw();
    // Drawing operations go here.
    m_renderer.Clear(Color::Green);

    m_renderer.EndDraw();
}

void Engine::Shutdown()
{
    m_isRunning = false;
}