# Coding Standards

These are initial project conventions. They can be refined as the codebase grows, but changes should be deliberate and consistent.

## Language and platform

- Use modern C++ where it improves ownership and correctness.
- Use the wide-character Win32 APIs consistently (`CreateWindowExW`, `RegisterClassExW`, `DispatchMessageW`, etc.).
- Keep Windows-specific implementation details in the appropriate subsystem.
- Include the headers that directly declare the APIs and types being used.

## Naming

- Classes and structs: PascalCase (`Window`, `RenderTarget`, `Point`).
- Methods: PascalCase (`Initialize`, `GetPosition`).
- Member variables: `m_` prefix (`m_hWnd`, `m_targetFPS`).
- Enum types and values: PascalCase (`WindowStyle::GameWindow`, `FrameRate::FPS60`).
- Constants: use clear descriptive names.

## Ownership and resources

- Prefer RAII and standard smart pointers for owned C++ objects.
- Make ownership explicit for COM interfaces and Win32 handles.
- Release every acquired COM interface exactly once.
- Do not return owning raw pointers. Document the lifetime of non-owning pointers.
- Make initialization and shutdown safe on partial failure and repeated calls where practical.

## Error handling

- Check Win32 and HRESULT-returning calls.
- Preserve useful error information; do not silently discard important HRESULT values.
- Avoid dereferencing nullable pointers.
- Keep error reporting separate from low-level resource cleanup where possible.

## Design

- Keep classes focused on one subsystem responsibility.
- Avoid speculative abstractions before a concrete use case exists.
- Keep frame scheduling in Engine and elapsed-time measurement in GameTimer.
- Document whether public getters return cached state or query the underlying operating system/resource.
- Mark unfinished behavior explicitly rather than leaving ambiguous stubs.

## Comments

Comments should explain intent, non-obvious constraints, and design rationale. Avoid comments that merely restate the next line of code.
