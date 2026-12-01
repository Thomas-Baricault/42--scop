#pragma once


#include <string>

#include <GL/glew.h>

#include "Mat4.hpp"
#include "Vec3.hpp"


class Shader final
{

    public:

        Shader() noexcept = default;
        Shader(const Shader&) = delete;
        Shader(Shader&& other) noexcept;
        Shader(const std::string& vertex, const std::string& fragment);

        ~Shader() noexcept;

        Shader& operator=(const Shader&) = delete;
        Shader& operator=(Shader&& other) noexcept;

        void setInt(const std::string& name, int value) const noexcept;
        void setFloat(const std::string& name, float value) const noexcept;
        void setVec3(const std::string& name, const Vec3& value) const noexcept;
        void setMat4(const std::string& name, const Mat4& value) const noexcept;

        void use() const noexcept;


    private:

        GLuint _handle = 0;


        static GLuint _compile(GLenum type, const std::string& src);

};
