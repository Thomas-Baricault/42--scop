#include <stdexcept>

#include "Mat4.hpp"


Mat4 Mat4::identity() noexcept
{
    Mat4 result;
    for (std::size_t i = 0; i < 4; i++)
        result._data[i][i] = 1;
    return (result);
}

Mat4::Mat4() noexcept
{
    for (std::size_t i = 0; i < 4; i++)
        for (std::size_t j = 0; j < 4; j++)
            this->_data[i][j] = 0;
    return;
}

Mat4 Mat4::operator*(const Mat4& other) const noexcept
{
    Mat4 result;
    for (std::size_t i = 0; i < 4; i++)
        for (std::size_t j = 0; j < 4; j++)
            for (std::size_t k = 0; k < 4; k++)
                result._data[i][j] += this->_data[i][k] * other(k, j);
    return (result);
}

const float& Mat4::operator()(std::size_t i, std::size_t j) const
{
    if (i >= 4 || j >= 4)
        throw std::out_of_range("matrix index out of range");
    return (this->_data[i][j]);
}

float& Mat4::operator()(std::size_t i, std::size_t j)
{
    if (i >= 4 || j >= 4)
        throw std::out_of_range("matrix index out of range");
    return (this->_data[i][j]);
}
