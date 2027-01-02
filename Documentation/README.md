# GameStudio Engine Documentation

This folder records the engine's architecture, current implementation, design rationale, development history, and unresolved work.

## Component documentation

- [Architecture](Architecture.md) — high-level component responsibilities and relationships.
- [Engine](Engine.md) — initialization, main loop, update/render flow, and shutdown.
- [Window](Window.md) — Win32 window creation, styles, positioning, and message handling.
- [Renderer](Renderer.md) — Direct2D factory and render-target ownership.
- [RenderTarget](RenderTarget.md) — HWND-backed Direct2D render target behavior.
- [GameTimer](GameTimer.md) — high-resolution timing and elapsed-time measurement.
- [Frame Pacing](FramePacing.md) — target frame rates and the current limiter.

## Project management

- [Design Decisions](DesignDecisions.md) — decisions and rationale that should remain visible as the design evolves.
- [Development Log](DevelopmentLog.md) — concise chronological record of completed milestones.
- [Outstanding Issues](OutstandingIssues.md) — actionable work, known defects, and decisions still required.
- [Coding Standards](CodingStandards.md) — conventions for future engine code.

## Documentation policy

These documents describe the repository as it currently exists, not an imagined finished engine. Items marked **Implemented** are present in the checked-in source. Items marked **Partial** or **Unresolved** must not be treated as completed.

Update the relevant component document and the outstanding-work list when implementation changes materially. Keep the development log chronological and concise.
