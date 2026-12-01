#include <cmath>

#include "Camera.hpp"
#include "defs.hpp"


Camera::Camera() noexcept
{
    this->setAspectRatio(1.0f);
    this->setFOV(45.0f * PI / 180.0f);
    this->setDistances(0.1f, 100.0f);
    this->_projection(3, 2) = -1.0f;
    return;
}

const Vec3& Camera::getPosition() const noexcept
{
    return (this->_position);
}

const Quat& Camera::getRotation() const noexcept
{
    return (this->_rotation);
}

float Camera::getFOV() const noexcept
{
    return (this->_fov);
}

float Camera::getAspectRatio() const noexcept
{
    return (this->_aspectRatio);
}

float Camera::getNear() const noexcept
{
    return (this->_near);
}

float Camera::getFar() const noexcept
{
    return (this->_far);
}

const Mat4& Camera::getView() const noexcept
{
    return (this->_view);
}

const Mat4& Camera::getProjection() const noexcept
{
    return (this->_projection);
}

void Camera::setPosition(const Vec3& value) noexcept
{
    this->_position = value;
    this->_updateView();
    return;
}

void Camera::setRotation(const Quat& value) noexcept
{
    this->_rotation = value;
    this->_updateView();
    return;
}

void Camera::setFOV(float value) noexcept
{
    this->_projection(1, 1) = 1.0f / std::tan(value / 2.0f);
    this->_projection(0, 0) = this->_projection(1, 1) / this->_aspectRatio;
    return;
}

void Camera::setAspectRatio(float value) noexcept
{
    this->_aspectRatio = value;
    this->_projection(0, 0) = this->_projection(1, 1) / value;
    return;
}

void Camera::setDistances(float near, float far) noexcept
{
    this->_near = near;
    this->_far = far;
    this->_projection(2, 2) = (far + near) / (near - far);
    this->_projection(2, 3) = (2.0f * near * far) / (near - far);
    return;
}

void Camera::_updateView()
{
    Quat inverse = this->_rotation.inverse();
    Vec3 right = inverse.rotate(Vec3::right());
    Vec3 up = inverse.rotate(Vec3::up());
    Vec3 forward = inverse.rotate(Vec3::forward());
    Vec3 translation = inverse.rotate(-this->_position);
    this->_view(0, 0) = right.x;
    this->_view(0, 1) = right.y;
    this->_view(0, 2) = right.z;
    this->_view(1, 0) = up.x;
    this->_view(1, 1) = up.y;
    this->_view(1, 2) = up.z;
    this->_view(2, 0) = forward.x;
    this->_view(2, 1) = forward.y;
    this->_view(2, 2) = forward.z;
    this->_view(0, 3) = translation.x;
    this->_view(1, 3) = translation.y;
    this->_view(2, 3) = translation.z;
    return;
}
