// GameStudio Engine
// Minimal Win32 window foundation.
//
// This file is intentionally limited to native window creation and
// message handling. Rendering, input, UI controls, and game logic
// will be implemented in separate engine components.

#include "Window.h"
#include <cwchar>
#include "Types.h"

constexpr wchar_t Window::CLASS_NAME[];

Window::Window(int width, int height, WindowStyle style, int x, int y, Color backColor)
    : m_hWnd(nullptr),
      m_hInstance(nullptr),
      m_BackgroundBrush(nullptr),
      m_width(width),
      m_height(height),
      m_Style(style),
      m_xPos(x),
      m_yPos(y),
      m_backColor(backColor)
{
}
Window::~Window() = default;

bool Window::Initialize(HINSTANCE hInstance, int nCmdShow)
{
    m_hInstance = hInstance;

    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(WNDCLASSEXW);
    windowClass.style = CS_HREDRAW | CS_VREDRAW;
    windowClass.lpfnWndProc = Window::WndProc;
    windowClass.hInstance = m_hInstance;
    windowClass.lpszClassName = CLASS_NAME;
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    // Properties we may want to use.
    // windowClass.hIcon =
    // windowClass.hIconSm =
    // windowClass.lpszMenuName =
    m_BackgroundBrush = CreateSolidBrush(
        m_backColor.ToCOLORREF());
    if (m_BackgroundBrush == nullptr)
    {
        MessageBoxW(
            nullptr,
            L"Failed to create background brush.",
            L"Graphics Error",
            MB_OK | MB_ICONERROR);

        return false;
    }
    windowClass.hbrBackground = m_BackgroundBrush;

    if (!RegisterClassExW(&windowClass))
    {
        DWORD error = GetLastError();

        wchar_t message[256];

        swprintf_s(
            message,
            L"RegisterClassExW failed.\nWindows error: %lu",
            error
        );

        MessageBoxW(nullptr, message, L"Window Error", MB_OK);

        return false;
    }    
    m_isClassRegistered = true;

    // Request a 1280 x 720 client area.
    RECT windowRect = { 0, 0, m_width, m_height };

    if (!AdjustWindowRectEx(&windowRect, m_DWstyle, FALSE, 0))
    {
        DWORD error = GetLastError();

        wchar_t message[256];

        swprintf_s(
            message,
            L"AdjustWindowRectEx failed.\nWindows error: %lu",
            error
        );

        MessageBoxW(nullptr, message, L"Window Error", MB_OK);

        return false;
    }
    m_hWnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"GameStudio Engine",
        m_DWstyle,
        m_xPos,
        m_yPos,
        windowRect.right - windowRect.left,
        windowRect.bottom - windowRect.top,
        nullptr,
        nullptr,
        m_hInstance,
        this);
    if (m_hWnd == nullptr)
    {
        DWORD error = GetLastError();

        wchar_t message[256];

        swprintf_s(
            message,
            L"CreateWindowExW failed.\nWindows error: %lu",
            error
        );

        MessageBoxW(nullptr, message, L"Window Error", MB_OK);

        return false;
    }
    ShowWindow(m_hWnd, nCmdShow);
    UpdateWindow(m_hWnd);

    return true;
}

bool Window::ProcessMessages()
{
    MSG message = {};

    while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE))
    {
        if (message.message == WM_QUIT)
            return false;

        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return true;
}

LRESULT CALLBACK Window::WndProc(
    HWND hWnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam)
{
    Window* window = nullptr;

    if (message == WM_NCCREATE)
    {
        const CREATESTRUCTW* createStruct =
            reinterpret_cast<const CREATESTRUCTW*>(lParam);

        window = static_cast<Window*>(createStruct->lpCreateParams);

        SetWindowLongPtrW(
            hWnd,
            GWLP_USERDATA,
            reinterpret_cast<LONG_PTR>(window));

        window->m_hWnd = hWnd;
    }
    else
    {
        window = reinterpret_cast<Window*>(
            GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    }

    if (window != nullptr)
        return window->HandleMessage(hWnd, message, wParam, lParam);

    return DefWindowProcW(hWnd, message, wParam, lParam);
}

LRESULT Window::HandleMessage(
    HWND hWnd,
    UINT message,

    WPARAM wParam,
    LPARAM lParam)
{
    switch (message)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_NCHITTEST:
    {
        LRESULT result = DefWindowProcW(
            hWnd, message, wParam, lParam);

        if (result == HTCLIENT)
            return HTCAPTION;

        return result;
        //return DefWindowProcW(hWnd, message, wParam, lParam);
        //return HTCAPTION;
    }
    default:
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }
}

void Window::SetBackColor(Color color)
{
    m_backColor = color;

    if (m_hWnd != nullptr)
    {
        InvalidateRect(m_hWnd, nullptr, TRUE);
    }
}

Color Window::GetBackColor() const
{
    return m_backColor;
}

WindowStyle Window::GetWindowStyle() const
{
    return m_Style;
}

DWORD Window::GetWin32WindowStyle() const
{
    DWORD value = 0;

    return value;
}

void Window::SetWindowStyle(WindowStyle style)
{
    DWORD DWstyle = static_cast<DWORD>(style);

    switch (DWstyle)
    {
        case 0x00CF0000: //WS_OVERLAPPEDWINDOW our Default window
        {

            break;
        }
        case 0x00000000: //WS_OVERLAPPED our BareWindow
        {

            break;
        }
        case 0x00010000: //WS_MAXIMIZEBOX our HasMaxBtn
        {

            break;
        }
        case 0x00020000: //WS_MINIMIZEBOX our HasMinBtn
        {

            break;
        }
        case 0x00040000: //WS_SIZEBOX / WS_THICKFRAME our IsSizeable
        {

            break;
        }
        case 0x00080000: //WS_SYSMENU our HasSystemMenu
        {

            break;
        }
        case 0x00100000: //WS_HSCROLL our HScrollbar
        {

            break;
        }
        case 0x00200000: //WS_VSCROLL our VScrollbar
        {

            break;
        }
        case 0x00400000: //WS_DLGFRAME our StdBorder
        {

            break;
        }
        case 0x00800000: //WS_BORDER our ThinBorder
        {

            break;
        }
        case 0x01000000: //WS_MAXIMIZE our IsMaximized
        {

            break;
        }
        case 0x02000000: //WS_CLIPCHILDREN our ClipChildren
        {

            break;
        }
        case 0x04000000: //WS_CLIPSIBLINGS our ClipSiblings
        {

            break;
        }
        case 0x08000000: //WS_DISABLED our IsDisabled
        {

            break;
        }
        case 0x10000000: //WS_VISIBLE our IsVisible
        {

            break;
        }
        case 0x20000000: //WS_MINIMIZE	our IsMinimized
        {

            break;
        }
        case 0x40000000: //WS_CHILD our ChildWindow
        {

            break;
        }
        case 0x80000000: //WS_POPUP our PopupWindow
        {

            break;
        }
    }
}
void Window::SetPosition(int x, int y) 
{
    m_xPos = x;
    m_yPos = y;
    SetWindowPos(
        m_hWnd,
        nullptr,
        m_xPos,
        m_yPos,
        0,
        0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE
    );
}
Point Window::GetPosition()
{
    Point value = Point(m_xPos, m_yPos);
    return value;
}
HWND Window::GetHandle()
{
    return m_hWnd;
}

void Window::Shutdown()
{
    if (m_hWnd)
    {
        DestroyWindow(m_hWnd);
        m_hWnd = nullptr;
    }
    if (m_BackgroundBrush)
    {
        DeleteObject(m_BackgroundBrush);
        m_BackgroundBrush = nullptr;
    }
    if (m_hInstance)
    {
        UnregisterClassW(CLASS_NAME, m_hInstance);
        m_hInstance = nullptr;
    }
}