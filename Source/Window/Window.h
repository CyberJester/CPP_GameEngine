#pragma once

#include <windows.h>
#include "Color.h"
#include "Types.h"
#ifdef GetWindowStyle
#undef GetWindowStyle
#endif
enum class WindowStyle : DWORD
{
    // See Flag Definition.txt
    // 
    BareWindow      = 0x00000000, // WS_OVERLAPPED
    HasMaxBtn       = 0x00010000, // WS_MAXIMIZEBOX
    HasMinBtn       = 0x00020000, // WS_MINIMIZEBOX
    IsSizeable      = 0x00040000, // WS_THICKFRAME
    HasSystemMenu   = 0x00080000, // WS_SYSMENU
    HScrollbar      = 0x00100000, // WS_HSCROLL
    VScrollbar      = 0x00200000, // WS_VSCROLL
    StdBorder       = 0x00400000, // WS_DLGFRAME
    ThinBorder      = 0x00800000, // WS_BORDER
    IsMaximized     = 0x01000000, // WS_MAXIMIZE
    ClipChildren    = 0x02000000, // WS_CLIPCHILDREN
    ClipSiblings    = 0x04000000, // WS_CLIPSIBLINGS
    IsDisabled      = 0x08000000, // WS_DISABLED
    IsVisible       = 0x10000000, // WS_VISIBLE
    IsMinimized     = 0x20000000, // WS_MINIMIZE
    ChildWindow     = 0x40000000, // WS_CHILD
    PopupWindow     = 0x80000000, // WS_POPUP
    AppWindow       = 0x00CF0000, // WS_OVERLAPPEDWINDOW
    GameWindow      = 0x80040000, //0x80840000
    FixedAppWindow  = 0x00Cb0000,
    FixedGameWindow = 0x80000000, // WS_POPUP
};
constexpr WindowStyle operator|(WindowStyle a, WindowStyle b)
{
    return static_cast<WindowStyle>(
        static_cast<int>(a) | static_cast<int>(b));
}
constexpr WindowStyle operator&(WindowStyle a, WindowStyle b)
{
    return static_cast<WindowStyle>(
        static_cast<int>(a) & static_cast<int>(b));
}

enum class WindowExStyle : DWORD
{
    None = 0x00000000,
    ToolWindow = WS_EX_TOOLWINDOW,
    AppWindow = WS_EX_APPWINDOW
};
constexpr WindowExStyle operator|(WindowExStyle a, WindowExStyle b)
{
    return static_cast<WindowExStyle>(
        static_cast<DWORD>(a) | static_cast<DWORD>(b));
}

constexpr WindowExStyle operator&(WindowExStyle a, WindowExStyle b)
{
    return static_cast<WindowExStyle>(
        static_cast<DWORD>(a) & static_cast<DWORD>(b));
}

class Window
{
public:

    // Constructor and destructor
    Window(
        int width = 800,
        int height = 800,
        WindowStyle style = WindowStyle::FixedAppWindow,
        int x = 0,
        int y = 0,
        Color backColor = Color::Cornflower_Blue
    );    
    ~Window();

    // Window properties
    void SetBackColor(Color color);
    Color GetBackColor() const;
    void SetBorder(bool enabled);
    void SetResizable(bool enabled);
    void SetHeader(bool enabled);

    bool HasBorder() const;
    bool IsResizable() const;
    bool HasHeader() const;

    void SetFullscreen(bool enabled);
    bool IsFullscreen() const;

    // Public methods
    bool Initialize(HINSTANCE hInstance, int nCmdShow);
    bool ProcessMessages();
    DWORD GetWin32WindowStyle() const;
    WindowStyle GetWindowStyle() const;
	GUID GetID() const;
    HWND GetHandle();
    void Shutdown();
    void SetPosition(int x, int y);
    Point GetPosition();
private:
    // Window message procedures
    static LRESULT CALLBACK WndProc(
        HWND hWnd,
        UINT message,
        WPARAM wParam,
        LPARAM lParam);

    LRESULT HandleMessage(
        HWND hWnd,
        UINT message,
        WPARAM wParam,
        LPARAM lParam);

    // Member variables
    HWND m_hWnd;
    HINSTANCE m_hInstance;
    bool m_isClassRegistered = false;

    GUID m_ID;

    int m_width;
    int m_height;
    int m_xPos = 0;
    int m_yPos = 0;
    WindowStyle m_Style = WindowStyle::FixedAppWindow;
    DWORD m_DWstyle = static_cast<DWORD>(m_Style);
    WindowExStyle m_ExStyle = WindowExStyle::None;
    DWORD m_DWExStyle = static_cast<DWORD>(m_ExStyle);    bool m_hasBorder;
    bool m_isResizable;
    bool m_hasHeader;
    bool m_isFullscreen;
    Color m_backColor;
    HBRUSH m_BackgroundBrush;

    // private methods
    void SetWindowStyle(WindowStyle style);

    // Window class identifier
    static constexpr wchar_t CLASS_NAME[] = L"GameStudioWindow";
};
