#include "Texture.hpp"


Texture::Texture(Texture&& other) noexcept
    : _handle(other._handle)
{
    other._handle = 0;
    return;
}

Texture::Texture(const tbaricault::images::Image& image)
{
    if (image)
    {
        glCreateTextures(GL_TEXTURE_2D, 1, &this->_handle);
        if (this->_handle)
        {
            glTextureStorage2D(
                this->_handle,
                1,
                GL_RGBA8,
                image.getSize().x, image.getSize().y
            );
            glTextureSubImage2D(
                this->_handle,
                0,
                0, 0,
                image.getSize().x, image.getSize().y,
                GL_RGBA, GL_UNSIGNED_BYTE,
                image.getPixels()
            );
        }
    }
    return;
}

Texture::~Texture()
{
    if (this->_handle)
        glDeleteTextures(1, &this->_handle);
    return;
}

Texture& Texture::operator=(Texture&& other) noexcept
{
    if (&other == this)
        return (*this);
    if (this->_handle)
        glDeleteTextures(1, &this->_handle);
    this->_handle = other._handle;
    other._handle = 0;
    return (*this);
}

GLuint Texture::getHandle() const noexcept
{
    return (this->_handle);
}
