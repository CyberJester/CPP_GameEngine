#pragma once
#include <windows.h>

struct Color
{
    unsigned char R;
    unsigned char G;
    unsigned char B;
    unsigned char A;

    Color()
        : R(0), G(0), B(0), A(255)
    {}
    Color(unsigned char r, unsigned char g,
        unsigned char b, unsigned char a = 255)
        : R(r), G(g), B(b), A(a)
    {}
    // Windows GDI conversion
    COLORREF ToCOLORREF() const;
    // Named colors
    static const Color Red;
    static const Color Green;
    static const Color Blue;
    static const Color Cornflower_Blue;
    static const Color Black;
    static const Color White;
    static const Color LightGray;
    static const Color Gray;
    static const Color DarkGray;
};
