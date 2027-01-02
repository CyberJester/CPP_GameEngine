# Frame Pacing

## Design target

The engine retains four target modes:

- 24 FPS — legacy baseline retained for compatibility with earlier animation timing.
- 30 FPS.
- 60 FPS.
- Unlimited (`FPSMAX`).

The setting is represented by `FrameRate` in `Engine.h`.

## Current implementation

`Engine::SetTargetFPS` converts the selected capped rate into a performance-counter interval using the frequency obtained during initialization:

- `frequency / 24`
- `frequency / 30`
- `frequency / 60`
- zero for unlimited

In `Engine::Run`, the next frame deadline is advanced by that interval. If the loop is early, it calls `Sleep(1)` and checks again. If it has fallen behind the next deadline, it resynchronizes the deadline to the current counter plus one interval.

## Important behavior and limitations

- `Sleep(1)` is a coarse wait, not a precision scheduler. Actual frame cadence depends on Windows scheduling and message processing.
- The current limiter is a simple deadline-based implementation; it has not yet been validated under sustained load or large frame overruns.
- Changing the target rate while the loop is running does not currently reset/recalculate the next deadline immediately.
- The unlimited mode skips the limiter and can consume substantial CPU.
- The current frame loop calls `Tick` only when a frame is executed, so delta time measures time between executed frames.

## Design rule

Keep frame pacing in `Engine`; keep elapsed-time measurement in `GameTimer`. Do not duplicate target-rate policy inside the timer.
