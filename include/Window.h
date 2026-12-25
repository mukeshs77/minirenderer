
#pragma once

#include <string>

#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif

#include <GLFW/glfw3.h>

class Window
{
public:

    // Constructor: creates and initializes the window
    Window(
        int width,
        int height,
        const std::string& title
    );

    // Destructor: releases window resources
    ~Window();

    // Check whether the window should close
    bool shouldClose() const;

    // Process keyboard, mouse and window events
    void pollEvents() const;

    // Display the newly rendered frame
    void swapBuffers() const;

    // Return the underlying GLFW window
    GLFWwindow* getNativeWindow() const;

    // Prevent copying of Window objects
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

private:

    // GLFW window pointer
    GLFWwindow* m_window = nullptr;

    // Handle framebuffer resizing
    static void framebufferSizeCallback(
        GLFWwindow* window,
        int width,
        int height
    );
// Handle keyboard input (e.g., ESC to quit)
static void keyCallback(
    GLFWwindow* window,
    int key,
    int scancode,
    int action,
    int mods
);


};

