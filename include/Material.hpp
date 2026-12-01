#pragma once


#include <string>
#include <unordered_map>

#include "Vec3.hpp"


class Material final
{

    public:

        std::string name;
        Vec3 ambient = Vec3(1.0f, 0.0f, 1.0f);
        Vec3 diffuse = Vec3(1.0f, 0.0f, 1.0f);
        Vec3 specular;
        Vec3 emissive;
        float shininess = 0;
        float refraction = 1;
        float opacity = 1;
        int illuminationModel = 0;


        static std::unordered_map<std::string, Material> load(const std::string& path);

        Material() noexcept = default;
        Material(const Material& other) noexcept = default;
        Material(Material&& other) noexcept = default;

        ~Material() noexcept = default;

        Material& operator=(const Material& other) noexcept = default;
        Material& operator=(Material&& other) noexcept = default;

};
