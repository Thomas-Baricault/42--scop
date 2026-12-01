#include <fstream>
#include <sstream>
#include <stdexcept>

#include "Material.hpp"


std::unordered_map<std::string, Material> Material::load(const std::string& path)
{
    std::ifstream f(path.c_str());
    if (!f)
        throw std::runtime_error("failed to open file");
    std::unordered_map<std::string, Material> result;
    Material material;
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
        else if (str == "newmtl")
        {
            if (!material.name.empty())
            {
                result[material.name] = material;
                material = Material();
            }
            if (!(iss >> material.name))
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'newmtl <name>\'");
            if (result.contains(material.name))
                throw std::runtime_error("invalid material name at line " + std::to_string(nLine) + ", material with the same name already defined");
        }
        else if (material.name.empty())
        {
            throw std::runtime_error("invalid instruction at line " + std::to_string(nLine) + ", first instruction must be newmtl");
        }
        else if (str == "Ka")
        {
            if (!(iss >> material.ambient.x >> material.ambient.y >> material.ambient.z))
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'Ka <r> <g> <b>\'");
        }
        else if (str == "Kd")
        {
            if (!(iss >> material.diffuse.x >> material.diffuse.y >> material.diffuse.z))
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'Kd <r> <g> <b>\'");
        }
        else if (str == "Ks")
        {
            if (!(iss >> material.specular.x >> material.specular.y >> material.specular.z))
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'Ks <r> <g> <b>\'");
        }
        else if (str == "Ke")
        {
            if (!(iss >> material.emissive.x >> material.emissive.y >> material.emissive.z))
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'Ke <r> <g> <b>\'");
        }
        else if (str == "Ns")
        {
            if (!(iss >> material.shininess))
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'Ns <value>\'");
        }
        else if (str == "Ni")
        {
            if (!(iss >> material.refraction))
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'Ni <value>\'");
        }
        else if (str == "d")
        {
            if (!(iss >> material.opacity))
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'d <value>\'");
        }
        else if (str == "illum")
        {
            if (!(iss >> material.illuminationModel))
                throw std::runtime_error("invalid syntax at line " + std::to_string(nLine) + ", expecting \'illum <value>\'");
        }
        else
            throw std::runtime_error("unknow keyword '" + str + "' at line " + std::to_string(nLine));
        if (iss >> str)
            throw std::runtime_error("invalid syntax at line " + std::to_string(nLine));
        nLine++;
    }
    if (!material.name.empty())
        result[material.name] = material;
    return (result);
}
