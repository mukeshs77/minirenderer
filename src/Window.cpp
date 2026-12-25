
#include <glad/gl.h>

#include "Window.h"

#include <iostream>
#include <stdexcept>

// Constructor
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

    // Request OpenGL 3.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE
    );

    // Create the GLFW window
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

    // Activate OpenGL context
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

    // Get framebuffer dimensions
    int framebufferWidth;
    int framebufferHeight;

    glfwGetFramebufferSize(
        m_window,
        &framebufferWidth,
        &framebufferHeight
    );

    // Set OpenGL viewport
    glViewport(
        0,
        0,
        framebufferWidth,
        framebufferHeight
    );

    // Register framebuffer resize callback
    glfwSetFramebufferSizeCallback(
        m_window,
        framebufferSizeCallback
    );

glfwSetKeyCallback(m_window, keyCallback);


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

// Check if window should close
bool Window::shouldClose() const
{
    return glfwWindowShouldClose(m_window);
}

// Process window events
void Window::pollEvents() const
{
    glfwPollEvents();
}

// Swap front and back buffers
void Window::swapBuffers() const
{
    glfwSwapBuffers(m_window);
}

// Return native GLFW window
GLFWwindow* Window::getNativeWindow() const
{
    return m_window;
}

// Framebuffer resize callback
void Window::framebufferSizeCallback(
    GLFWwindow* window,
    int width,
    int height
)
{
    (void)window;
    glViewport(0, 0, width, height);
}

void Window::keyCallback(
    GLFWwindow* window,
    int key,
    int scancode,
    int action,
    int mods
)
{
    (void)scancode;
    (void)mods;

    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        glfwSetWindowShouldClose(window, GLFW_TRUE);
   }
}
