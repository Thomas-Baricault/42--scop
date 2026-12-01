#pragma once


class Vec3 final
{

    public:

        float x = 0;
        float y = 0;
        float z = 0;


        static Vec3 one() noexcept;
        static Vec3 left() noexcept;
        static Vec3 right() noexcept;
        static Vec3 down() noexcept;
        static Vec3 up() noexcept;
        static Vec3 backward() noexcept;
        static Vec3 forward() noexcept;

        static Vec3 cross(const Vec3& a, const Vec3& b) noexcept;

        Vec3() noexcept = default;
        Vec3(const Vec3& other) noexcept = default;
        Vec3(Vec3&& other) noexcept = default;
        Vec3(float x, float y, float z) noexcept;

        ~Vec3() noexcept = default;

        Vec3& operator=(const Vec3& other) noexcept = default;
        Vec3& operator=(Vec3&& other) noexcept = default;

        Vec3& operator+=(const Vec3& other) noexcept;
        Vec3& operator-=(const Vec3& other) noexcept;

        Vec3 operator+(const Vec3& other) const noexcept;
        Vec3 operator-(const Vec3& other) const noexcept;
        Vec3 operator-() const noexcept;

        Vec3 operator*(float other) const noexcept;
        Vec3 operator/(float other) const noexcept;

        Vec3 normalize() const noexcept;

};
