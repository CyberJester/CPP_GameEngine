# GameTimer

Source: `Source/Engine/GameTimer.h` and `Source/Engine/GameTimer.cpp`.

## Responsibility

`GameTimer` uses `QueryPerformanceFrequency` and `QueryPerformanceCounter` to measure elapsed time at high resolution. It tracks delta time, total elapsed time, pause/stop state, and a coarse measured frame rate.

## Public interface

- `Initialize()` obtains the performance-counter frequency and returns zero on success or the Windows error code on failure.
- `Reset()` establishes a new time baseline and clears accumulated timing state.
- `Start()` resumes a stopped timer and accounts for paused time.
- `Stop()` records the stop time.
- `Tick()` updates the current counter value and computes delta time.
- `GetDeltaTime()` returns the most recent tick interval in seconds.
- `GetTotalTime()` returns elapsed running time excluding paused intervals.
- `GetMeasuredRate()` returns the most recently stored integer frame count for a one-second measurement window.

## Timing behavior

Delta time is calculated as:

`(currentCounter - previousCounter) / performanceCounterFrequency`

Negative deltas are clamped to zero. While stopped, `Tick` sets delta time to zero.

## Measurement caveat

The timer's measured-rate counter is a coarse integer count. It is updated when its accumulated time crosses one second, subtracting one second from the accumulator. It is not the same calculation as the engine's current diagnostic average (`frameCount / debugElapsed`) and should not be treated as the authoritative target frame rate.

## Outstanding work

Review the measured-rate window and naming, decide whether it belongs in GameTimer or Engine, and add tests for pause/resume, long frame gaps, and counter failures. Keep target frame scheduling in Engine and elapsed-time measurement in GameTimer.
