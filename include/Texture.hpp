#pragma once


#include <GL/glew.h>

#include <tbaricault/images.hpp>


class Texture final
{

    public:

        Texture() noexcept = default;
        Texture(const Texture&) = delete;
        Texture(Texture&& other) noexcept;
        Texture(const tbaricault::images::Image& image);

        ~Texture();

        Texture& operator=(const Texture&) = delete;
        Texture& operator=(Texture&& other) noexcept;

        GLuint getHandle() const noexcept;


    protected:

        GLuint _handle = 0;

};
