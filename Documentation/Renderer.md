# Renderer

Source: `Source/Graphics/Renderer.h` and `Source/Graphics/Renderer.cpp`.

## Responsibility

`Renderer` owns one Direct2D factory and a collection of render targets. It provides a central point for creating targets, selecting the active target, and forwarding basic drawing operations.

## Current interface

- `Initialize()` creates a single-threaded Direct2D factory with `D2D1CreateFactory`.
- `CreateRenderTarget(HWND)` creates and initializes a `RenderTarget`, stores it in a vector of `unique_ptr`, and returns its GUID.
- `GetRenderTarget(GUID)` searches the collection.
- `SetActiveRenderTarget(GUID)` selects a target.
- `BeginDraw()`, `Clear(Color)`, and `EndDraw()` forward to the active target.
- `Shutdown()` clears target ownership and releases the factory.

## Ownership

The renderer owns render targets through `std::unique_ptr`. A pointer returned by `GetRenderTarget` is non-owning and remains valid only while that target remains in the renderer's collection.

The factory is shared with render targets. A render target does not release the factory; the renderer releases its factory after clearing the target collection.

## Current limitations

- `BeginDraw` and `EndDraw` dereference the active target without checking for null.
- `EndDraw` discards the HRESULT returned by the render target, so drawing failures and device-loss conditions are not handled.
- Visibility is stored on `RenderTarget`, but the renderer does not currently use it to control drawing.
- No resize handling or render-target recreation path is implemented.
- The renderer currently has only basic clear/begin/end drawing operations; no sprite, text, geometry, or effect pipeline exists yet.
