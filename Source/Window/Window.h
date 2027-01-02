#pragma once

#include <windows.h>
#include "Color.h"
#include "Types.h"

enum class WindowStyle
{
    // See Flag Definition.txt
    // 
    BareWindow    = 0x00000000,
    HasMaxBtn     = 0x00010000,
    HasMinBtn     = 0x00020000,
    IsSizeable    = 0x00040000,
    HasSystemMenu = 0x00080000,
    HScrollbar    = 0x00100000,
    VScrollbar    = 0x00200000,
    StdBorder     = 0x00400000,
    ThinBorder    = 0x00800000,
    IsMaximized   = 0x01000000,
    ClipChildren  = 0x02000000,
    ClipSiblings  = 0x04000000,
    IsDisabled    = 0x08000000,
    IsVisible     = 0x10000000,
    IsMinimized   = 0x20000000,
    ChildWindow   = 0x40000000,
    PopupWindow   = 0x80000000,
    AppWindow     = 0x00CF0000,
    GameWindow    = 0x80840000
    //FixedAppWindow =
    //FixedGameWindow =
    //ToolWindow =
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

class Window
{
public:

    // Constructor and destructor
    Window(
        int width = 800,
        int height = 800,
        WindowStyle style = WindowStyle::GameWindow,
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

    int m_width;
    int m_height;
    int m_xPos = 0;
    int m_yPos = 0;
    WindowStyle m_Style = WindowStyle::GameWindow;
    DWORD m_DWstyle = static_cast<DWORD>(m_Style);
    bool m_hasBorder;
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
