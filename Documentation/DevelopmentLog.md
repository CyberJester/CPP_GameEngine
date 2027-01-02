# Development Log

Chronological milestones recorded from the project's development history. This is a summary, not a substitute for source history.

## December 28, 2026 — Window and engine foundation

- Began moving the engine foundation from the earlier C# WinForms direction to native C++ and Win32.
- Established the Window class and message-processing loop.
- Added configurable window dimensions and a shared Color type.
- Added GameTimer using QueryPerformanceFrequency and QueryPerformanceCounter.
- Introduced the Engine class to coordinate initialization and the run loop.

## December 29, 2026 — Frame pacing and graphics foundation

- Added target frame-rate modes for 24, 30, 60, and unlimited.
- Kept frame pacing in Engine and timing measurement in GameTimer.
- Introduced Renderer and RenderTarget classes using Direct2D.
- Added render-target creation, GUID lookup, and active-target selection.

## December 30–31, 2026 — Window style investigation

- Investigated Win32 window-style values and their relationship to the WindowStyle flag representation.
- Moved toward a WindowStyle enum whose values correspond directly to native Win32 style bits.
- Examined client-area sizing with AdjustWindowRectEx.
- Investigated borderless-window movement and WM_NCHITTEST.

## January 1, 2027 — GitHub workflow established

- Established the `CyberJester/CPP_GameEngine` GitHub repository as the shared project repository.
- Resolved local repository and Visual Studio/GitHub Desktop path confusion.
- Completed a commit and push and verified that the repository contained the pushed test change.

## January 2, 2027 — Documentation baseline

- Read the current repository source and created this initial documentation set.
- Identified incomplete Window methods, incomplete lifecycle cleanup, and graphics resize/error-handling gaps for tracking.
