#pragma once
#include <cstdint>


struct Point
{
    int x = 0;
    int y = 0;
};
struct PointF
{
    float x = 0.0f;
    float y = 0.0f;
};
struct Size
{
    int width = 0;
    int height = 0;
};

struct SizeF
{
    float width = 0.0f;
    float height = 0.0f;
};

struct Rectangle
{
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
};

struct RectangleF
{
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
};