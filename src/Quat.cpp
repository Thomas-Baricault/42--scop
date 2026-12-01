#include <algorithm>
#include <cmath>

#include "Quat.hpp"


Quat Quat::fromEulerAngles(double pitch, double yaw, double roll) noexcept
{
    double cx = std::cos(pitch * 0.5);
    double sx = std::sin(pitch * 0.5);
    double cy = std::cos(yaw * 0.5);
    double sy = std::sin(yaw * 0.5);
    double cz = std::cos(roll * 0.5);
    double sz = std::sin(roll * 0.5);
    return (Quat(
        sx * cy * cz - cx * sy * sz,
        cx * sy * cz + sx * cy * sz,
        cx * cy * sz - sx * sy * cz,
        cx * cy * cz + sx * sy * sz
    ));
}

Quat::Quat(double x, double y, double z, double w) noexcept
    : x(x)
    , y(y)
    , z(z)
    , w(w)
{
    return;
}

Quat& Quat::operator*=(const Quat& other) noexcept
{
    double x = this->x;
    double y = this->y;
    double z = this->z;
    double w = this->w;
    this->x = w * other.x + x * other.w + y * other.z - z * other.y;
    this->y = w * other.y - x * other.z + y * other.w + z * other.x;
    this->z = w * other.z + x * other.y - y * other.x + z * other.w;
    this->w = w * other.w - x * other.x - y * other.y - z * other.z;
    return (*this);
}

Quat Quat::operator*(const Quat& other) const noexcept
{
    return Quat(
        this->w * other.x + this->x * other.w + this->y * other.z - this->z * other.y,
        this->w * other.y - this->x * other.z + this->y * other.w + this->z * other.x,
        this->w * other.z + this->x * other.y - this->y * other.x + this->z * other.w,
        this->w * other.w - this->x * other.x - this->y * other.y - this->z * other.z
    );
}

Quat Quat::inverse() const noexcept
{
    double norm = this->x * this->x + this->y * this->y + this->z * this->z + this->w * this->w;
    return Quat(
        -this->x / norm,
        -this->y / norm,
        -this->z / norm,
            this->w / norm
    );
}

Quat Quat::normalize() const noexcept
{
    double norm = std::sqrt(
        this->x * this->x +
        this->y * this->y +
        this->z * this->z +
        this->w * this->w
    );
    return (
        norm == 0
        ? Quat()
        : Quat(
            this->x / norm,
            this->y / norm,
            this->z / norm,
            this->w / norm
        )
    );
}

Vec3 Quat::rotate(const Vec3& v) const noexcept
{
    return (Vec3(
        (1 - 2 * this->y * this->y - 2 * this->z * this->z) * v.x + (2 * this->x * this->y - 2 * this->w * this->z) * v.y + (2 * this->x * this->z + 2 * this->w * this->y) * v.z,
        (2 * this->x * this->y + 2 * this->w * this->z) * v.x + (1 - 2 * this->x * this->x - 2 * this->z * this->z) * v.y + (2 * this->y * this->z - 2 * this->w * this->x) * v.z,
        (2 * this->x * this->z - 2 * this->w * this->y) * v.x + (2 * this->y * this->z + 2 * this->w * this->x) * v.y + (1 - 2 * this->x * this->x - 2 * this->y * this->y) * v.z
    ));
}
