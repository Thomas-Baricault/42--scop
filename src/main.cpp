#include <exception>
#include <iostream>
#include <memory>
#include <span>
#include <string>

#include <GL/glew.h>

#include <tbaricault/cli.hpp>

#include "Mesh.hpp"
#include "Shader.hpp"
#include "Window.hpp"


int callback(const tbaricault::cli::Context& context, const tbaricault::cli::Command& command)
{
    if (tbaricault::glfwwrapper::Runtime _{})
    {
        glewInit();
        Window window;
        if (!window)
        {
            context.getErr() << "Error: failed to create the window" << std::endl;
            return (1);
        }

        try
        {
            window.setObject(std::make_shared<Object>(command.getArg<tbaricault::cli::Positional<std::string>>("object").getValue()));
        }
        catch (const std::exception& e)
        {
            context.getErr() << "Error: failed to load the object: " << e.what() << std::endl;
            return (1);
        }

        try
        {
            window.setShader(std::make_shared<Shader>(
                "shaders/vertex.glsl",
                "shaders/fragment.glsl"
            ));
        }
        catch (const std::exception& e)
        {
            context.getErr() << "Error: failed to load the shader: " << e.what() << std::endl;
            return (1);
        }

        try
        {
            tbaricault::images::Image img(command.getArg<tbaricault::cli::Positional<std::string>>("texture").getValue());
            if (!img)
                throw std::runtime_error("failed to open file");
            window.setTexture(std::make_shared<Texture>(img));
        }
        catch (const std::exception& e)
        {
            context.getErr() << "Error: failed to load the texture: " << e.what() << std::endl;
            return (1);
        }

        window.enableVSync();
        while (window)
        {
            window.update();
            tbaricault::glfwwrapper::events::poll(0);
        }
    }
    return (0);
}

int main(int argc, char** argv)
{
    return (tbaricault::cli::run(
        tbaricault::cli::Command()
            .setCallback(callback)
            .setName(argv[0])
            .setDescription("")
            .add(tbaricault::cli::Positional<std::string>()
                .setName("object")
                .setDescription("Path to an .obj file"))
            .add(tbaricault::cli::Positional<std::string>()
                .setName("texture")
                .setDescription("Path to an image file used as a texture")),
        std::span(argv + 1, argc - 1)
    ));
}
