#pragma once


#include <string>
#include <vector>

#include <GL/glew.h>

#include "Material.hpp"
#include "Shader.hpp"
#include "Vec2.hpp"
#include "Vec3.hpp"


class Mesh final
{

    public:

        struct Vertex
        {

            Vec3 position;
            Vec3 normal;
            Vec2 uv;

        };


        Mesh() noexcept = default;
        Mesh(const Mesh&) = delete;
        Mesh(Mesh&& other) noexcept;
        Mesh(const std::vector<Vertex>& vertices, const Material& material = {});

        ~Mesh() noexcept;

        Mesh& operator=(const Mesh&) = delete;
        Mesh& operator=(Mesh&& other) noexcept;

        void normalize(const Vec3& min, const Vec3& max) noexcept;

        void draw(const Shader& shader) const noexcept;


    private:

        GLuint _vao = 0;
        GLuint _vbo = 0;
        GLsizei _nVertex = 0;
        Material _material;

};
