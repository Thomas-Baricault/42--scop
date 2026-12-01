#include "Vec2.hpp"


Vec2::Vec2(float v) noexcept
    : x(v)
    , y(v)
{
    return;
}

Vec2::Vec2(float x, float y) noexcept
    : x(x)
    , y(y)
{
    return;
}

Vec2 Vec2::operator+(const Vec2& other) const noexcept
{
    return Vec2(
        this->x + other.x,
        this->y + other.y
    );
}

Vec2 Vec2::operator*(float other) const noexcept
{
    return Vec2(
        this->x * other,
        this->y * other
    );
}