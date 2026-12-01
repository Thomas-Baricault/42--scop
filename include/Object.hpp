#pragma once


#include <string>
#include <vector>

#include "Mat4.hpp"
#include "Mesh.hpp"
#include "Quat.hpp"
#include "Shader.hpp"
#include "Vec3.hpp"


class Object final
{

    public:

        Object() noexcept = default;
        Object(const Object& other) = default;
        Object(Object&& other) noexcept = default;
        Object(const std::string& path);

        ~Object() noexcept = default;

        Object& operator=(const Object& other) = default;
        Object& operator=(Object&& other) noexcept = default;

        const Vec3& getPosition() const noexcept;
        const Quat& getRotation() const noexcept;
        const Vec3& getScale() const noexcept;
        const Mat4& getModel() const noexcept;

        void setPosition(const Vec3& value) noexcept;
        void setRotation(const Quat& value) noexcept;
        void setScale(const Vec3& value) noexcept;

        void draw(const Shader& shader) const noexcept;


    private:

        Vec3 _position;
        Quat _rotation;
        Vec3 _scale = Vec3::one();
        Mat4 _model = Mat4::identity();
        std::vector<Mesh> _meshes;


        void _updateModel() noexcept;

};
