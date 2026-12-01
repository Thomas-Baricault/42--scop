#pragma once


#include "Mat4.hpp"
#include "Quat.hpp"
#include "Vec3.hpp"


class Camera final
{

    public:

        Camera() noexcept;
        Camera(const Camera& other) noexcept = default;
        Camera(Camera&& other) noexcept = default;

        ~Camera() noexcept = default;

        Camera& operator=(const Camera& other) noexcept = default;
        Camera& operator=(Camera&& other) noexcept = default;

        const Vec3& getPosition() const noexcept;
        const Quat& getRotation() const noexcept;
        float getFOV() const noexcept;
        float getAspectRatio() const noexcept;
        float getNear() const noexcept;
        float getFar() const noexcept;
        const Mat4& getView() const noexcept;
        const Mat4& getProjection() const noexcept;

        void setPosition(const Vec3& value) noexcept;
        void setRotation(const Quat& value) noexcept;
        void setFOV(float value) noexcept;
        void setAspectRatio(float value) noexcept;
        void setDistances(float near, float far) noexcept;


    private:

        Vec3 _position;
        Quat _rotation;
        float _fov = 45;
        float _aspectRatio = 1;
        float _near = 0;
        float _far = 100;
        Mat4 _view = Mat4::identity();
        Mat4 _projection = Mat4::identity();


        void _updateView();

};
