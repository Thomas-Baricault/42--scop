#include <fstream>
#include <sstream>
#include <unordered_map>

#include "Material.hpp"
#include "Object.hpp"


Object::Object(const std::string& path)
{
    std::ifstream f(path.c_str());
    if (!f)
        throw std::runtime_error("failed to open file");
    std::unordered_map<std::string, Material> materials;
    Material material;
    material.ambient = Vec3(0.0f, 0.0f, 0.0f);
    material.diffuse = Vec3(0.5f, 0.5f, 0.5f);
    material.specular = Vec3(0.5f, 0.5f, 0.5f);
    std::vector<Vec3> points;
    std::vector<Vec2> uvs;
    std::vector<Vec3> normals;
    std::vector<Mesh::Vertex> vertices;
    Vec3 min;
    Vec3 max;
    std::string line;
    std::size_t nLine = 1;
    while (std::getline(f, line))
    {
        std::istringstream iss(line);
        std::string str;
        iss >> str;
        if (str.empty() || str.front() == '#')
        {
            nLine++;
            continue;
        }
        else if (str == "v")
        {
            Vec3 point;
            if (iss >> point.x >> point.y >> point.z)
                points.push_back(point);
            else
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'v <x> <y> <z>\'");
            if (points.size() == 1 || point.x < min.x)
                min.x = point.x;
            if (points.size() == 1 || point.x > max.x)
                max.x = point.x;
            if (points.size() == 1 || point.y < min.y)
                min.y = point.y;
            if (points.size() == 1 || point.y > max.y)
                max.y = point.y;
            if (points.size() == 1 || point.z < min.z)
                min.z = point.z;
            if (points.size() == 1 || point.z > max.z)
                max.z = point.z;
        }
        else if (str == "vt")
        {
            Vec2 uv;
            if (iss >> uv.x >> uv.y)
                uvs.push_back(uv);
            else
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'vt <u> <v>\'");
        }
        else if (str == "vn")
        {
            Vec3 normal;
            if (iss >> normal.x >> normal.y >> normal.z)
                normals.push_back(normal);
            else
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'vn <x> <y> <z>\'");
        }
        else if (str == "f")
        {
            struct Index
            {
                int point = 0;
                int uv = 0;
                int normal = 0;
            };
            std::vector<Index> indices;
            while (true)
            {
                if (!(iss >> str))
                    break;
                std::istringstream issIndex(str);
                std::getline(issIndex, str, '/');
                try
                {
                    Index index;
                    index.point = std::stoi(str);
                    if (index.point == 0)
                        throw std::runtime_error("invalid point index 0 at line " + std::to_string(nLine));
                    if (std::getline(issIndex, str, '/'))
                    {
                        if (!str.empty())
                        {
                            index.uv = std::stoi(str);
                            if (index.uv == 0)
                                throw std::runtime_error("invalid uv index 0 at line " + std::to_string(nLine));
                        }
                        if (std::getline(issIndex, str, '/') && !str.empty())
                        {
                            index.normal = std::stoi(str);
                            if (index.normal == 0)
                                throw std::runtime_error("invalid normal index 0 at line " + std::to_string(nLine));
                        }
                    }
                    indices.push_back(index);
                }
                catch (const std::exception& e)
                {
                    throw std::runtime_error("invalid index at line " + std::to_string(nLine));
                }
            }
            if (indices.size() < 3)
                throw std::runtime_error("invalid number of face index at line " + std::to_string(nLine) + " expecting at least 3");
            for (int i = 1; i < static_cast<int>(indices.size() - 1); i++)
            {
                int li[3] = {0, i, i + 1};
                for (int j = 0; j < 3; j++)
                {
                    Index& k = indices.at(li[j]);
                    if (std::abs(k.point) > static_cast<int>(points.size()))
                        throw std::runtime_error("invalid point index " + std::to_string(k.point) + " at line " + std::to_string(nLine));
                    if (std::abs(k.uv) > static_cast<int>(uvs.size()))
                        throw std::runtime_error("invalid uv index " + std::to_string(k.uv) + " at line " + std::to_string(nLine));
                    if (std::abs(k.normal) > static_cast<int>(normals.size()))
                        throw std::runtime_error("invalid normal index " + std::to_string(k.normal) + " at line " + std::to_string(nLine));
                    if (k.point < 0)
                        k.point += points.size() + 1;
                    if (k.uv < 0)
                        k.uv += uvs.size() + 1;
                    if (k.normal < 0)
                        k.normal += normals.size() + 1;
                }
                Vec3 normal = Vec3::cross(
                    points.at(indices.at(i).point - 1) - points.at(indices.at(0).point - 1),
                    points.at(indices.at(i + 1).point - 1) - points.at(indices.at(0).point - 1)
                ).normalize();
                for (int j = 0; j < 3; j++)
                {
                    const Index& k = indices.at(li[j]);
                    vertices.push_back({
                        points.at(k.point - 1),
                        k.normal ? normals.at(k.normal - 1) : normal,
                        k.uv ? uvs.at(k.uv - 1) : Vec2(-1.0f)
                    });
                }
            }
        }
        else if (str == "s")
        {
            int group;
            if (!(iss >> group))
            {
                iss.clear();
                if (!(iss >> str) || str != "off")
                    throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'s <group>|off\'");
            }
            else
            {
                // TODO
            }
        }
        else if (str == "o")
        {
            if (!(iss >> str))
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'o <name>\'");
        }
        else if (str == "mtllib")
        {
            bool found = false;
            std::string folder = path;
            std::size_t i = folder.rfind('/');
            if (i == std::string::npos)
                folder.clear();
            else
                folder = folder.substr(0, i + 1);
            while (iss >> str)
            {
                found = true;
                try
                {
                    std::unordered_map<std::string, Material> newMaterials = Material::load(folder + str);
                    for (const auto& [name, material] : newMaterials)
                        materials.insert_or_assign(std::move(name), std::move(material));
                }
                catch (const std::exception& e)
                {
                    throw std::runtime_error(std::string("failed to load material library: ") + e.what());
                }
            }
            if (!found)
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting at least 1 material library \'mtllib <path0> [path1] [path2]...\'");
        }
        else if (str == "usemtl")
        {
            if (!(iss >> str))
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'usemtl <name>\'");
            if (!materials.contains(str))
                throw std::runtime_error("unknow material '" + str + "' at line " + std::to_string(nLine));
            if (!vertices.empty())
            {
                this->_meshes.emplace_back(vertices, material);
                vertices.clear();
            }
            material = materials.at(str);
        }
        else
            throw std::runtime_error("unknow keyword '" + str + "' at line " + std::to_string(nLine));
        if (iss >> str)
            throw std::runtime_error("invalid syntax at line " + std::to_string(nLine));
        nLine++;
    }
    if (!vertices.empty())
        this->_meshes.emplace_back(vertices, material);
    for (auto& mesh : this->_meshes)
        mesh.normalize(min, max);
    return;
}

const Vec3& Object::getPosition() const noexcept
{
    return (this->_position);
}

const Quat& Object::getRotation() const noexcept
{
    return (this->_rotation);
}

const Vec3& Object::getScale() const noexcept
{
    return (this->_scale);
}

const Mat4& Object::getModel() const noexcept
{
    return (this->_model);
}

void Object::setPosition(const Vec3& value) noexcept
{
    this->_position = value;
    this->_model(0, 3) = value.x;
    this->_model(1, 3) = value.y;
    this->_model(2, 3) = value.z;
    return;
}

void Object::setRotation(const Quat& value) noexcept
{
    this->_rotation = value;
    this->_updateModel();
    return;
}

void Object::setScale(const Vec3& value) noexcept
{
    this->_scale = value;
    this->_updateModel();
    return;
}

void Object::draw(const Shader& shader) const noexcept
{
    shader.setMat4("uModel", this->_model);
    for (const auto& mesh : this->_meshes)
        mesh.draw(shader);
    return;
}

void Object::_updateModel() noexcept
{
    Vec3 right = this->_rotation.rotate(Vec3::right());
    Vec3 up = this->_rotation.rotate(Vec3::up());
    Vec3 forward = this->_rotation.rotate(Vec3::forward());
    this->_model(0, 0) = right.x * this->_scale.x;
    this->_model(1, 0) = right.y * this->_scale.x;
    this->_model(2, 0) = right.z * this->_scale.x;
    this->_model(0, 1) = up.x * this->_scale.y;
    this->_model(1, 1) = up.y * this->_scale.y;
    this->_model(2, 1) = up.z * this->_scale.y;
    this->_model(0, 2) = forward.x * this->_scale.z;
    this->_model(1, 2) = forward.y * this->_scale.z;
    this->_model(2, 2) = forward.z * this->_scale.z;
    return;
}
