# Outstanding Issues and Work Queue

This is the working list of unfinished items and known risks. Items should be checked off only after the implementation is changed and verified.

## Priority 1 — Complete the Window class

- [ ] Implement or remove the declared border, resizable, header, and fullscreen setters/getters. Define exact semantics before implementation.
- [ ] Implement `GetWin32WindowStyle()`; it currently returns zero.
- [ ] Finish or remove `SetWindowStyle()`; its current switch has empty cases and does not translate or apply styles.
- [ ] Review the `WindowStyle` bitwise operators and use `DWORD` rather than casting through signed `int`.
- [ ] Define how changing style after HWND creation works. If styles are changed dynamically, update the HWND style and refresh the non-client frame correctly.
- [ ] Replace the all-client-area `HTCAPTION` behavior with deliberate `WM_NCHITTEST` regions so future client input and controls remain usable.
- [ ] Make `GetPosition()` report actual window position or clearly document cached-position semantics.
- [ ] Keep cached position and dimensions synchronized with native move/resize messages.
- [ ] Recreate/update the background brush when the background color changes, or move background painting to a more suitable rendering path.
- [ ] Make initialization failure paths release any brush and unregister a class if it was registered.
- [ ] Ensure `Shutdown()` is safe when called repeatedly and only unregisters a class owned by this instance.

## Priority 2 — Engine lifecycle

- [ ] Make `Engine::Shutdown()` explicitly shut down graphics and window resources in a safe order.
- [ ] Add cleanup when `Engine::Initialize()` fails partway through.
- [ ] Ensure the active render target is valid before BeginDraw/Clear/EndDraw.
- [ ] Decide whether Engine should expose measured FPS separately from configured target FPS; avoid the ambiguous `GetFPS()` name.

## Priority 3 — Graphics correctness

- [ ] Check and propagate the HRESULT from Direct2D `EndDraw`.
- [ ] Add render-target resize handling and call `ID2D1HwndRenderTarget::Resize` as appropriate.
- [ ] Define and enforce `RenderTarget::IsVisible()` behavior.
- [ ] Add a render-target recreation/recovery path for `D2DERR_RECREATE_TARGET`.
- [ ] Guard Renderer::BeginDraw and Renderer::EndDraw against a null active target.
- [ ] Define ownership and lifetime expectations for pointers returned by `GetRenderTarget`.

## Priority 4 — Timing and frame pacing

- [ ] Validate the frame limiter under load and during missed deadlines.
- [ ] Define behavior when target FPS changes while the engine is running.
- [ ] Review the timer's one-second measured-rate accumulator and whether it should be retained.
- [ ] Test timer pause/resume and long-frame behavior.
- [ ] Consider a more efficient wait strategy later; do not add complexity until basic cadence and responsiveness are measured.

## Later engine capabilities

- [ ] Establish a separate Game/application class and its lifecycle.
- [ ] Add input handling without coupling it to Direct2D drawing.
- [ ] Define a resize/viewport policy.
- [ ] Plan resource management and rendering abstractions after the core window/render loop is stable.

## Working rule

The immediate task is the Window class. Do not allow later graphics or game-system ideas to displace the Priority 1 work unless a blocking dependency is discovered.
