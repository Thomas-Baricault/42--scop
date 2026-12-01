#pragma once


#include <memory>

#include <tbaricault/glfwwrapper.hpp>

#include "Camera.hpp"
#include "Object.hpp"
#include "Shader.hpp"
#include "Texture.hpp"


class Window
    : public tbaricault::glfwwrapper::Window
{

    public:

        Window();
        Window(const Window&) = delete;
        Window(Window&& other) noexcept = default;

        virtual ~Window() noexcept = default;

        Window& operator=(const Window&) = delete;
        Window& operator=(Window&& other) noexcept = default;

        void setObject(const std::shared_ptr<Object>& value) noexcept;
        void setShader(const std::shared_ptr<Shader>& value) noexcept;
        void setTexture(const std::shared_ptr<Texture>& value) noexcept;


    protected:

        virtual bool _render() override;
        virtual void _handleKey(tbaricault::glfwwrapper::Keyboard::Key key, int scancode, tbaricault::glfwwrapper::Keyboard::Action action, unsigned char modifiers) override;


    private:

        Camera _camera;
        std::shared_ptr<Object> _object;
        std::shared_ptr<Shader> _shader;
        bool _wireframe = false;
        bool _showTexture = false;
        Texture _blank;
        std::shared_ptr<Texture> _texture;

};
