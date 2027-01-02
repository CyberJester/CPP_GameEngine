# Design Decisions

This file records decisions that should remain stable unless a deliberate redesign is agreed.

## Platform and rendering

- **Native Win32 windowing.** The engine uses the Win32 API directly to retain control over window creation, message processing, styles, and native integration.
- **Direct2D rendering.** Direct2D is the current 2D rendering foundation.
- **No SDL dependency.** The current direction is to build on Win32 and Direct2D rather than introduce SDL.
- **Separate window and graphics components.** Window owns HWND concerns; Graphics owns Direct2D objects.

## Engine organization

- **Engine owns orchestration.** The Engine coordinates the window, timer, renderer, and frame loop.
- **GameTimer measures time.** High-resolution elapsed-time measurement belongs in GameTimer.
- **Engine controls frame pacing.** Target frame-rate policy and scheduling belong in Engine.
- **Multiple render targets.** Renderer maintains a collection of render targets and selects an active target rather than assuming one permanent target.

## Frame-rate targets

Retain 24 FPS as a legacy baseline while also supporting 30 FPS, 60 FPS, and unlimited operation.

## Window styles

The current `WindowStyle` values mirror Win32 `WS_*` bit values in a `DWORD`. Preset values are combinations of native flags. This avoids a translation table for the core style bits, but requires care with flag operations and with styles whose behavior is not represented by a single independent bit.

## Borderless movement

The current `WM_NCHITTEST` implementation treats the whole client area as `HTCAPTION` to allow dragging. This is temporary, not the final interaction model: future controls and client input require region-aware hit testing.

## Documentation discipline

Record implemented behavior separately from plans. Update [Outstanding Issues](OutstandingIssues.md) when an issue is fixed or newly discovered.
