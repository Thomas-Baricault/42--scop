#include <cmath>

#include "Vec3.hpp"


Vec3 Vec3::one() noexcept
{
    return Vec3(1.0f, 1.0f, 1.0f);
}

Vec3 Vec3::left() noexcept
{
    return Vec3(-1.0f, 0.0f, 0.0f);
}

Vec3 Vec3::right() noexcept
{
    return Vec3(1.0f, 0.0f, 0.0f);
}

Vec3 Vec3::down() noexcept
{
    return Vec3(0.0f, -1.0f, 0.0f);
}

Vec3 Vec3::up() noexcept
{
    return Vec3(0.0f, 1.0f, 0.0f);
}

Vec3 Vec3::backward() noexcept
{
    return Vec3(0.0f, 0.0f, -1.0f);
}

Vec3 Vec3::forward() noexcept
{
    return Vec3(0.0f, 0.0f, 1.0f);
}

Vec3 Vec3::cross(const Vec3& a, const Vec3& b) noexcept
{
    return Vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

Vec3::Vec3(float x, float y, float z) noexcept
    : x(x)
    , y(y)
    , z(z)
{
    return;
}

Vec3& Vec3::operator+=(const Vec3& other) noexcept
{
    this->x += other.x;
    this->y += other.y;
    this->z += other.z;
    return (*this);
}

Vec3& Vec3::operator-=(const Vec3& other) noexcept
{
    this->x -= other.x;
    this->y -= other.y;
    this->z -= other.z;
    return (*this);
}

Vec3 Vec3::operator+(const Vec3& other) const noexcept
{
    return Vec3(
        this->x + other.x,
        this->y + other.y,
        this->z + other.z
    );
}

Vec3 Vec3::operator-(const Vec3& other) const noexcept
{
    return Vec3(
        this->x - other.x,
        this->y - other.y,
        this->z - other.z
    );
}

Vec3 Vec3::operator-() const noexcept
{
    return Vec3(
        -this->x,
        -this->y,
        -this->z
    );
}

Vec3 Vec3::operator*(float other) const noexcept
{
    return Vec3(
        this->x * other,
        this->y * other,
        this->z * other
    );
}

Vec3 Vec3::operator/(float other) const noexcept
{
    return Vec3(
        this->x / other,
        this->y / other,
        this->z / other
    );
}

Vec3 Vec3::normalize() const noexcept
{
    double magnitude = std::sqrt(
        this->x * this->x +
        this->y * this->y +
        this->z * this->z
    );
    return (
        magnitude == 0
        ? Vec3(1, 0, 0)
        : Vec3(
            this->x / magnitude,
            this->y / magnitude,
            this->z / magnitude
        )
    );
}
