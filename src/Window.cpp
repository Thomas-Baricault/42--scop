#include <tbaricault/colors.hpp>
#include <tbaricault/images.hpp>

#include "defs.hpp"
#include "Vec3.hpp"
#include "Window.hpp"


Window::Window()
    : tbaricault::glfwwrapper::Window("scop")
{
    if (*this)
    {
        this->_camera.setPosition({0, 0, -3});
        this->_camera.setRotation(Quat::fromEulerAngles(0, PI, 0));
        tbaricault::colors::RGBA data = 0xffffffff;
        this->_blank = tbaricault::images::Image({1, 1}, &data);
    }
    return;
}

void Window::setObject(const std::shared_ptr<Object>& value) noexcept
{
    this->_object = value;
    return;
}

void Window::setShader(const std::shared_ptr<Shader>& value) noexcept
{
    this->_shader = value;
    return;
}

void Window::setTexture(const std::shared_ptr<Texture>& value) noexcept
{
    this->_texture = value;
    return;
}

bool Window::_render()
{
    tbaricault::glfwwrapper::Window::_render();

    glClearColor(0.7f, 0.6f, 0.5f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);

    Object& object = *this->_object.get();
    Shader& shader = *this->_shader.get();
    shader.use();

    auto size = this->getContentSize();
    this->_camera.setAspectRatio(static_cast<float>(size.x) / static_cast<float>(size.y));

    shader.setMat4("uView", this->_camera.getView());
    shader.setMat4("uProjection", this->_camera.getProjection());
    shader.setVec3("uViewPos", this->_camera.getPosition());
    shader.setVec3("uLight.position", Vec3(10.0f, 10.0f, -10.0f));
    shader.setVec3("uLight.color", Vec3(1.0f, 1.0f, 1.0f));

    glActiveTexture(GL_TEXTURE0);
    if (this->_showTexture)
        glBindTexture(GL_TEXTURE_2D, this->_texture.get()->getHandle());
    else
        glBindTexture(GL_TEXTURE_2D, this->_blank.getHandle());
    shader.setInt("uTexture", 0);

    if (this->_wireframe)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    object.draw(shader);

    object.setRotation(object.getRotation() * Quat::fromEulerAngles(0, PI * 0.005f, 0));

    return (true);
}

void Window::_handleKey(tbaricault::glfwwrapper::Keyboard::Key key, int, tbaricault::glfwwrapper::Keyboard::Action action, unsigned char)
{
    if (action == tbaricault::glfwwrapper::Keyboard::Action::Released)
        return;
    switch (key)
    {
        case tbaricault::glfwwrapper::Keyboard::Key::Escape:
        {
            this->close();
            break;
        }
        case tbaricault::glfwwrapper::Keyboard::Key::A:
        {
            this->_camera.setPosition(this->_camera.getPosition() + Vec3::right() * 0.1f);
            break;
        }
        case tbaricault::glfwwrapper::Keyboard::Key::D:
        {
            this->_camera.setPosition(this->_camera.getPosition() + Vec3::left() * 0.1f);
            break;
        }
        case tbaricault::glfwwrapper::Keyboard::Key::W:
        {
            this->_camera.setPosition(this->_camera.getPosition() + Vec3::forward() * 0.1f);
            break;
        }
        case tbaricault::glfwwrapper::Keyboard::Key::S:
        {
            this->_camera.setPosition(this->_camera.getPosition() + Vec3::backward() * 0.1f);
            break;
        }
        case tbaricault::glfwwrapper::Keyboard::Key::E:
        {
            this->_camera.setPosition(this->_camera.getPosition() + Vec3::up() * 0.1f);
            break;
        }
        case tbaricault::glfwwrapper::Keyboard::Key::Q:
        {
            this->_camera.setPosition(this->_camera.getPosition() + Vec3::down() * 0.1f);
            break;
        }
        case tbaricault::glfwwrapper::Keyboard::Key::Space:
        {
            this->_showTexture = !this->_showTexture;
            break;
        }
        case tbaricault::glfwwrapper::Keyboard::Key::Enter:
        {
            this->_wireframe = !this->_wireframe;
            break;
        }
        default:
            break;
    }
    return;
}
