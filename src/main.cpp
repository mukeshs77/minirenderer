

#include <iostream>
#include <string>
#include <exception>

#include <glad/gl.h>

#include "Window.h"
#include "Shader.h"
#include "Renderer.h"

int main()
{
    std::cout << "Starting MiniRenderer...\n";

    try
    {
        // Create application window
        Window window(
            1000,
            700,
            "MiniRenderer - Renderer System"
        );

        // Load shaders
        Shader shader(
            std::string(SHADER_DIR) + "/basic.vert",
            std::string(SHADER_DIR) + "/basic.frag"
        );

        // Triangle vertex positions
        float vertices[] = {
            -0.5f, -0.5f, 0.0f,
             0.5f, -0.5f, 0.0f,
             0.0f,  0.5f, 0.0f
        };

        // Create Renderer
        Renderer renderer(vertices, 3);

        // Rendering loop
        while (!window.shouldClose())
        {
            window.pollEvents();

            glClearColor(0.08f, 0.09f, 0.12f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            shader.use();
            renderer.draw();

            window.swapBuffers();
        }

        std::cout << "MiniRenderer closing...\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << "Renderer error: "
                  << error.what() << '\n';
        return -1;
    }

    std::cout << "MiniRenderer closed.\n";

    return 0;
}
