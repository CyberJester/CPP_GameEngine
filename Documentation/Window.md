# Window

Source: `Source/Window/Window.h` and `Source/Window/Window.cpp`.

## Responsibility

The `Window` class wraps the Win32 window lifecycle and exposes a small engine-facing interface. It currently registers a window class, creates an HWND, processes messages, stores basic geometry/style state, and provides access to the native handle.

## Construction

The constructor accepts width, height, a `WindowStyle`, initial x/y position, and a background `Color`. Defaults currently are 800 x 800, `WindowStyle::GameWindow`, position (0, 0), and Cornflower Blue.

The requested width and height are used as the desired client dimensions. `AdjustWindowRectEx` expands the rectangle for the selected non-client style before `CreateWindowExW` is called.

## WindowStyle

`WindowStyle` uses `DWORD` as its underlying type and assigns values corresponding to Win32 `WS_*` style constants. It includes individual flags and two presets:

- `AppWindow = 0x00CF0000` — the `WS_OVERLAPPEDWINDOW` combination.
- `GameWindow = 0x80840000` — a popup-style combination currently intended as a game window.

The enum values are native Win32 style bits, not a separate compact flag scheme. Combining flags should preserve the full `DWORD` bit pattern. The current overloaded operators cast through `int`; changing those casts to `DWORD` is a cleanup item, particularly because the popup bit occupies the high bit.

## Message handling

The static `WndProc` associates the `Window*` instance with the HWND during `WM_NCCREATE` using `GWLP_USERDATA`. Subsequent messages are forwarded to `HandleMessage`.

Currently handled messages:

- `WM_DESTROY` posts `WM_QUIT`.
- `WM_NCHITTEST` calls `DefWindowProcW` and converts an `HTCLIENT` result to `HTCAPTION`.

The latter currently makes the entire client area behave like a title-bar drag region. This is a temporary/simple borderless-window movement technique; it will also interfere with future client-area mouse interaction and must be replaced with deliberate hit-test regions when controls or input are added.

## Current public operations

The header declares color accessors, border/resizable/header/fullscreen properties, message processing, style accessors, HWND access, shutdown, and position accessors.

Not all declared operations are implemented. In particular, several setters/getters are declarations only, and `GetWin32WindowStyle()` currently returns zero. `SetWindowStyle()` contains an unfinished switch and is not yet a working style translator.

## Known implementation concerns

- `SetPosition` updates cached coordinates and calls `SetWindowPos`; `GetPosition` returns the cached coordinates rather than querying the actual HWND position.
- Width/height are not yet synchronized with later resize messages.
- The class-registration and brush cleanup paths need to handle partial initialization failures.
- `Shutdown` destroys the HWND, deletes the background brush, and unregisters the class, but the engine does not currently call it explicitly.
- Changing the stored background color does not recreate the registered class brush; invalidation alone will continue using the brush created during initialization.
- The border/header/resizable/fullscreen property methods still need defined semantics and implementations.

## Immediate development focus

Complete the style/property model, define correct native hit testing for movable borderless windows, finish geometry accessors, and make initialization/shutdown safe on every success and failure path. See [Outstanding Issues](OutstandingIssues.md).
