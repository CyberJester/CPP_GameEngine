# RenderTarget

Source: `Source/Graphics/RenderTarget.h` and `Source/Graphics/RenderTarget.cpp`.

## Responsibility

A `RenderTarget` wraps an `ID2D1HwndRenderTarget` associated with a Win32 HWND. It stores a GUID identifier, dimensions captured at initialization, a visibility flag, and a non-owning pointer to the shared Direct2D factory.

## Initialization

`Initialize(factory, hwnd)` generates a GUID, validates the factory and HWND, obtains the HWND client rectangle, records its width and height, and creates an HWND render target using the shared factory.

The GUID is used by `Renderer` to find and activate a render target.

## Drawing

- `BeginDraw()` calls the underlying Direct2D `BeginDraw` when the COM pointer is valid.
- `EndDraw()` returns the underlying HRESULT, or `E_POINTER` if no target exists.
- `Clear(Color)` converts 8-bit RGBA channels to Direct2D floating-point color components and clears the target.

## Visibility and cleanup

`SetVisible` and `IsVisible` only store/read a boolean at present; they do not hide the HWND or suppress rendering. `Shutdown` releases the Direct2D render target and clears the factory pointer. The renderer owns the factory's lifetime.

## Outstanding work

- Respond to HWND size changes and call the appropriate Direct2D resize operation.
- Define what render-target visibility means and enforce it in the renderer.
- Handle `EndDraw` failures, including target recreation when required.
- Decide whether render-target dimensions should be queried dynamically or maintained through resize notifications.
