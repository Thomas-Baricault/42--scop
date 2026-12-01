#include <stdexcept>

#include <tbaricault/filesystem.hpp>

#include "Shader.hpp"


Shader::Shader(Shader&& other) noexcept
    : _handle(other._handle)
{
    other._handle = 0;
    return;
}

Shader::Shader(const std::string& vertex, const std::string& fragment)
{
    std::string vertexSrc;
    std::string fragmentSrc;
    if (!tbaricault::filesystem::read(vertex, vertexSrc))
        throw std::runtime_error("failed to read vertex shader file");
    if (!tbaricault::filesystem::read(fragment, fragmentSrc))
        throw std::runtime_error("failed to read fragment shader file");
    GLuint vertexHandle = Shader::_compile(GL_VERTEX_SHADER, vertexSrc);
    GLuint fragmentHandle = Shader::_compile(GL_FRAGMENT_SHADER, fragmentSrc);
    this->_handle = glCreateProgram();
    if (!this->_handle)
    {
        glDeleteShader(vertexHandle);
        glDeleteShader(fragmentHandle);
        throw std::runtime_error("failed to create shader program");
    }
    glAttachShader(this->_handle, vertexHandle);
    glAttachShader(this->_handle, fragmentHandle);
    glLinkProgram(this->_handle);
    GLint success = GL_FALSE;
    glGetProgramiv(this->_handle, GL_LINK_STATUS, &success);
    glDeleteShader(vertexHandle);
    glDeleteShader(fragmentHandle);
    if (!success)
    {
        GLint length = 0;
        glGetProgramiv(this->_handle, GL_INFO_LOG_LENGTH, &length);
        std::string log(length, '\0');
        glGetProgramInfoLog(this->_handle, length, nullptr, log.data());
        glDeleteProgram(this->_handle);
        this->_handle = 0;
        throw std::runtime_error("shader linking failed: " + log);
    }
    return;
}

Shader::~Shader() noexcept
{
    if (this->_handle)
        glDeleteProgram(this->_handle);
    return;
}

Shader& Shader::operator=(Shader&& other) noexcept
{
    if (&other == this)
        return (*this);
    if (this->_handle)
        glDeleteProgram(this->_handle);
    this->_handle = other._handle;
    other._handle = 0;
    return (*this);
}

void Shader::setInt(const std::string& name, int value) const noexcept
{
    glUniform1i(
        glGetUniformLocation(this->_handle, name.c_str()),
        value
    );
    return;
}

void Shader::setFloat(const std::string& name, float value) const noexcept
{
    glUniform1f(
        glGetUniformLocation(this->_handle, name.c_str()),
        value
    );
    return;
}

void Shader::setVec3(const std::string& name, const Vec3& value) const noexcept
{
    glUniform3fv(
        glGetUniformLocation(this->_handle, name.c_str()),
        1,
        &value.x
    );
    return;
}

void Shader::setMat4(const std::string& name, const Mat4& value) const noexcept
{
    glUniformMatrix4fv(
        glGetUniformLocation(this->_handle, name.c_str()),
        1,
        GL_TRUE,
        &value(0, 0)
    );
    return;
}

void Shader::use() const noexcept
{
    glUseProgram(this->_handle);
    return;
}

GLuint Shader::_compile(GLenum type, const std::string& src)
{
    GLuint handle = glCreateShader(type);
    if (!handle)
        throw std::runtime_error("failed to create shader");
    const char* ptr = src.c_str();
    glShaderSource(handle, 1, &ptr, nullptr);
    glCompileShader(handle);
    GLint success = GL_FALSE;
    glGetShaderiv(handle, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        GLint length = 0;
        glGetShaderiv(handle, GL_INFO_LOG_LENGTH, &length);
        std::string log(length, '\0');
        glGetShaderInfoLog(handle, length, nullptr, log.data());
        glDeleteShader(handle);
        throw std::runtime_error("shader compilation failed: " + log);
    }
    return (handle);
}
