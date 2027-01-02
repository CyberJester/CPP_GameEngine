# Architecture Overview

## Current design

GameStudio Engine is a native Windows C++ application. The Win32 layer owns the application window and message queue. The engine coordinates timing and frame execution. The graphics layer owns Direct2D resources and presents drawing operations through an active render target.

```text
Main.cpp
  |
  +-- Engine
        |
        +-- Window             Win32 HWND and message processing
        |
        +-- GameTimer          QueryPerformanceCounter timing
        |
        +-- Renderer           Direct2D factory and target collection
              |
              +-- RenderTarget HWND-backed ID2D1HwndRenderTarget

Common
  +-- Color
  +-- Point / Size / Rectangle types
```

## Responsibilities

### Application entry point
`Source/Main.cpp` creates the `Engine`, calls `Initialize`, enters `Run`, and then calls `Shutdown`.

### Engine
Coordinates initialization, the main loop, update/render calls, and target frame pacing. It should own orchestration, not low-level Win32 or Direct2D implementation details.

### Window
Owns the native window handle, registers the window class, creates the HWND, dispatches messages to instance handling, and exposes window properties and operations.

### Graphics
`Renderer` owns the Direct2D factory and a collection of `RenderTarget` objects. Each render target wraps an HWND render target. The renderer selects one target as active and forwards drawing operations to it.

### Common
Provides reusable value types and the `Color` structure used across engine components.

## Intended boundaries

- Window creation and input/message processing belong in the Window subsystem.
- Direct2D resource management belongs in Graphics.
- Frame scheduling belongs in Engine.
- Elapsed-time measurement belongs in GameTimer.
- Game objects and application-specific behavior should eventually be separate from the engine infrastructure.

## Current limitations

This is an early foundation, not yet a complete engine architecture. There is no established game/application class, input subsystem, resource manager, device-loss recovery strategy, or complete resize pipeline. The renderer currently exposes only basic clear/begin/end operations. See [Outstanding Issues](OutstandingIssues.md).
