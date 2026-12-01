#pragma once


#include "Vec3.hpp"


class Quat final
{

    public:

        double x = 0;
        double y = 0;
        double z = 0;
        double w = 1;


        static Quat fromEulerAngles(double pitch, double yaw, double roll) noexcept;

        Quat() noexcept = default;
        Quat(const Quat& other) noexcept = default;
        Quat(Quat&& other) noexcept = default;
        Quat(double x, double y, double z, double w) noexcept;

        ~Quat() noexcept = default;

        Quat& operator=(const Quat& other) noexcept = default;
        Quat& operator=(Quat&& other) noexcept = default;

        Quat& operator*=(const Quat& other) noexcept;
        Quat operator*(const Quat& other) const noexcept;

        Quat inverse() const noexcept;
        Quat normalize() const noexcept;

        Vec3 rotate(const Vec3& v) const noexcept;

};
