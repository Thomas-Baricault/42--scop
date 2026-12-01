#pragma once


class Vec2 final
{

    public:

        float x = 0;
        float y = 0;


        Vec2() noexcept = default;
        Vec2(const Vec2& other) noexcept = default;
        Vec2(Vec2&& other) noexcept = default;
        Vec2(float value) noexcept;
        Vec2(float x, float y) noexcept;

        ~Vec2() noexcept = default;

        Vec2& operator=(const Vec2& other) noexcept = default;
        Vec2& operator=(Vec2&& other) noexcept = default;

        Vec2 operator+(const Vec2& other) const noexcept;
        Vec2 operator*(float other) const noexcept;

};
