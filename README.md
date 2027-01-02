# GameStudio Engine

GameStudio Engine is a native C++ Windows game-engine project built on the Win32 API and Direct2D. The current repository contains the initial engine foundation: native window creation and message dispatch, a high-resolution timer, frame pacing, and a Direct2D renderer with render-target management.

The project is under active development. The documentation deliberately distinguishes implemented behavior from declared-but-unfinished functionality.

## Current source layout

- `Source/Common/` — shared types and color definitions.
- `Source/Engine/` — engine lifecycle, main loop, and timing.
- `Source/Graphics/` — Direct2D renderer and render targets.
- `Source/Window/` — Win32 window implementation and style research.
- `Resources/` — project resources.
- `CPP_GameEngine.slnx` and `CPPstart.vcxproj` — Visual Studio solution/project files.

## Documentation

Start with [Documentation/README.md](Documentation/README.md). It links to the architecture overview, component notes, design decisions, development log, and outstanding work.

## Current development focus

The immediate focus is completing and stabilizing the `Window` class before expanding the engine's higher-level functionality. Important unfinished items are tracked in [Outstanding Issues](Documentation/OutstandingIssues.md).

## Technology

- C++ / Win32 API
- Direct2D
- QueryPerformanceCounter / QueryPerformanceFrequency
- Visual Studio

The repository's `main` branch is the shared project baseline.
