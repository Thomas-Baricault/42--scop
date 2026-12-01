#include <fstream>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

#include "Mesh.hpp"


Mesh::Mesh(Mesh&& other) noexcept
    : _vao(other._vao)
    , _vbo(other._vbo)
    , _nVertex(other._nVertex)
    , _material(other._material)
{
    other._vao = 0;
    other._vbo = 0;
    other._nVertex = 0;
    return;
}

Mesh::Mesh(const std::vector<Vertex>& vertices, const Material& material)
    : _nVertex(vertices.size())
    , _material(material)
{
    glGenVertexArrays(1, &this->_vao);
    glGenBuffers(1, &this->_vbo);

    glBindVertexArray(this->_vao);
    glBindBuffer(GL_ARRAY_BUFFER, this->_vbo);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, position)
    );
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, normal)
    );
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(
        2,
        2,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, uv)
    );
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    return;
}

Mesh::~Mesh() noexcept
{
    if (this->_vao)
        glDeleteVertexArrays(1, &this->_vao);
    if (this->_vbo)
        glDeleteBuffers(1, &this->_vbo);
    return;
}

Mesh& Mesh::operator=(Mesh&& other) noexcept
{
    if (&other == this)
        return (*this);
    if (this->_vao)
        glDeleteVertexArrays(1, &this->_vao);
    if (this->_vbo)
        glDeleteBuffers(1, &this->_vbo);
    this->_vao = other._vao;
    this->_vbo = other._vbo;
    this->_nVertex = other._nVertex;
    this->_material = other._material;
    other._vao = 0;
    other._vbo = 0;
    other._nVertex = 0;
    return (*this);
}

void Mesh::normalize(const Vec3& min, const Vec3& max) noexcept
{
    Vec3 offset = min + (max - min) / 2.0f;
    float factor = 2.0f / std::max(std::max(max.x - min.x, max.y - min.y), max.z - min.z);
    glBindBuffer(GL_ARRAY_BUFFER, this->_vbo);
    Vertex* vertices = static_cast<Vertex*>(glMapBuffer(GL_ARRAY_BUFFER, GL_READ_WRITE));
    for (GLsizei i = 0; i < this->_nVertex; i++)
    {
        vertices[i].position = (vertices[i].position - offset) * factor;
        Vec3& p = vertices[i].position;
        Vec3& n = vertices[i].normal;
        if (vertices[i].uv.x == -1.0f)
        {
            float ax = std::abs(n.x);
            float ay = std::abs(n.y);
            float az = std::abs(n.z);
            if (ax >= ay && ax >= az)
            {
                if (n.x >= 0.0f)
                    vertices[i].uv = Vec2(-p.z, p.y);
                else
                    vertices[i].uv = Vec2(p.z, p.y);
            }
            else if (ay >= ax && ay >= az)
            {
                if (n.y >= 0.0f)
                    vertices[i].uv = Vec2(p.x, -p.z);
                else
                    vertices[i].uv = Vec2(p.x, p.z);
            }
            else
            {
                if (n.z >= 0.0f)
                    vertices[i].uv = Vec2(p.x, p.y);
                else
                    vertices[i].uv = Vec2(-p.x, p.y);
            }
            vertices[i].uv = vertices[i].uv * 0.5f + Vec2(0.5f, 0.5f);
        }
    }
    glUnmapBuffer(GL_ARRAY_BUFFER);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    return;
}

void Mesh::draw(const Shader& shader) const noexcept
{
    shader.setVec3("uMaterial.ambient", this->_material.ambient);
    shader.setVec3("uMaterial.diffuse", this->_material.diffuse);
    shader.setVec3("uMaterial.specular", this->_material.specular);
    shader.setFloat("uMaterial.shininess", this->_material.shininess);
    shader.setFloat("uMaterial.refraction", this->_material.refraction);
    shader.setFloat("uMaterial.opacity", this->_material.opacity);
    shader.setInt("uMaterial.illuminationModel", this->_material.illuminationModel);
    glBindVertexArray(this->_vao);
    glDrawArrays(GL_TRIANGLES, 0, this->_nVertex);
    glBindVertexArray(0);
    return;
}
