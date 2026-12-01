#pragma once


#include <cstddef>
#include <initializer_list>


class Mat4 final
{

    public:

        static Mat4 identity() noexcept;

        Mat4() noexcept;
        Mat4(const Mat4& other) noexcept = default;
        Mat4(Mat4&& other) noexcept = default;

        ~Mat4() noexcept = default;

        Mat4& operator=(const Mat4& other) noexcept = default;
        Mat4& operator=(Mat4&& other) noexcept = default;

        Mat4 operator*(const Mat4& other) const noexcept;

        const float& operator()(std::size_t i, std::size_t j) const;
        float& operator()(std::size_t i, std::size_t j);


    private:

        float _data[4][4];

};
