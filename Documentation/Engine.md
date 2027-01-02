# Engine

Source: `Source/Engine/Engine.h` and `Source/Engine/Engine.cpp`.

## Responsibility

The `Engine` coordinates the main application lifecycle. It owns a `Window`, `GameTimer`, and `Renderer`.

## Public interface

- `Initialize(HINSTANCE, int)` — initializes the window, renderer, main render target, and timer.
- `Run()` — processes messages and executes the frame loop.
- `Shutdown()` — currently clears the running flag.
- `SetTargetFPS(FrameRate)` — selects 24, 30, 60, or unlimited frame pacing.
- `GetFPS()` — returns the selected target mode; despite its name, this is not the measured FPS.
- `Update()` — currently an empty extension point.
- `Render()` — currently begins drawing, clears the active target green, and ends drawing.

## Initialization order

1. Initialize the Win32 window.
2. Initialize the Direct2D renderer.
3. Create a render target for the window HWND.
4. Set that target active and verify lookup.
5. Initialize and reset the high-resolution timer.
6. Query the performance-counter frequency and establish the default 60 FPS target interval.

## Main loop

The loop processes pending Windows messages on each iteration. When a capped frame is not yet due, it calls `Sleep(1)`. When due, it ticks the timer, calls `Update`, calls `Render`, and updates diagnostic frame measurements.

The current debug output reports a measured average over an approximately one-second accumulation period.

## Important distinction

`GetFPS()` returns the configured `FrameRate` enum, not a live measured frame rate. The measured value is currently diagnostic output in `Run()`; `GameTimer::GetMeasuredRate()` also exists but has separate coarse one-second counting behavior.

## Incomplete lifecycle

`Engine::Shutdown()` does not yet call `Renderer::Shutdown()` or `Window::Shutdown()`. The renderer destructor performs its own shutdown, but the window destructor is currently defaulted. Explicit, ordered teardown and failure-path cleanup remain outstanding.
