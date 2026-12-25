#include <glad/gl.h>

#include "Window.h"

#include <iostream>
#include <stdexcept>

Window::Window(
    int width,
    int height,
    const std::string& title
)
{
    // Initialize GLFW
    if (!glfwInit())
    {
        throw std::runtime_error(
            "GLFW initialization failed!"
        );
    }

    // Request OpenGL 3.3 Core
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE
    );

    // Create the window
    m_window = glfwCreateWindow(
        width,
        height,
        title.c_str(),
        nullptr,
        nullptr
    );

    if (!m_window)
    {
        glfwTerminate();

        throw std::runtime_error(
            "Window creation failed!"
        );
    }

    // Activate the OpenGL context
    glfwMakeContextCurrent(m_window);

    // Initialize GLAD
    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
    {
        glfwDestroyWindow(m_window);
        m_window = nullptr;

        glfwTerminate();

        throw std::runtime_error(
            "GLAD initialization failed!"
        );
    }

    // Set the initial viewport
    int framebufferWidth;
    int framebufferHeight;

    glfwGetFramebufferSize(
        m_window,
        &framebufferWidth,
        &framebufferHeight
    );

    glViewport(
        0,
        0,
        framebufferWidth,
        framebufferHeight
    );

    // Register resize callback
    glfwSetFramebufferSizeCallback(
        m_window,
        framebufferSizeCallback
    );

    std::cout << "Window created successfully!\n";

    std::cout << "OpenGL Version: "
              << glGetString(GL_VERSION) << '\n';
}

// Destructor
Window::~Window()
{
    if (m_window)
    {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }

    glfwTerminate();

    std::cout << "Window destroyed.\n";
}

// Check window closing status
bool Window::shouldClose() const
{
    return glfwWindowShouldClose(m_window);
}

// Process events
void Window::pollEvents() const
{
    glfwPollEvents();
}

// Display rendered frame
void Window::swapBuffers() const
{
    glfwSwapBuffers(m_window);
}

// Return GLFW window pointer
GLFWwindow* Window::getNativeWindow() const
{
    return m_window;
}

// Handle framebuffer resizing
void Window::framebufferSizeCallback(
    GLFWwindow* window,
    int width,
    int height
)
{
    glViewport(0, 0, width, height);
}
