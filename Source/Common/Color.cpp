#include "Color.h"

const Color Color::Red = Color(255, 0, 0);
const Color Color::Green = Color(0, 255, 0);
const Color Color::Blue = Color(0, 0, 255);
const Color Color::Cornflower_Blue = Color(100, 149, 237);
const Color Color::Black = Color(0, 0, 0);
const Color Color::White = Color(255, 255, 255);
const Color Color::LightGray = Color(192,192,192);
const Color Color::Gray = Color(128, 128, 128);
const Color Color::DarkGray = Color(64, 64, 64);

COLORREF Color::ToCOLORREF() const
{
    return RGB(R, G, B);
}