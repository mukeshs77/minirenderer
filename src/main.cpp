#include <iostream>
#include <exception>
#include <string>

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Window.h"
#include "Shader.h"
#include "Renderer.h"
#include "Camera.h"

int main()
{
    std::cout << "Starting MiniRenderer...\n";

    try
    {
        // 1. Create the application window
        Window window(800, 600, "MiniRenderer");

        // 2. Load the shaders
        Shader shader(
            std::string(SHADER_DIR) + "/basic.vert",
            std::string(SHADER_DIR) + "/basic.frag"
        );

Shader lightShader(
    std::string(SHADER_DIR) + "/light.vert",
    std::string(SHADER_DIR) + "/light.frag"
);

        // 3. Define cube  vertex positions

float vertices[] =
{
    // Front face (+Z)
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,

     0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,

    // Back face (-Z)
     0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f,

    -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,

    // Left face (-X)
    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f,  0.5f, -1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f, -1.0f, 0.0f, 0.0f,

    -0.5f,  0.5f,  0.5f, -1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f, -1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f,

    // Right face (+X)
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,

     0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,

    // Top face (+Y)
    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,

     0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f,

    // Bottom face (-Y)
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, -1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f, 0.0f,

     0.5f, -0.5f,  0.5f,  0.0f, -1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, -1.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f, 0.0f
};

        // 4. Create the renderer
        Renderer renderer(vertices, 36);
// Create renderer for the light source
Renderer lightRenderer(vertices, 36);
	        // 5. Create the camera
        Camera camera;

        // 6. Create the perspective projection matrix
        glm::mat4 projection = glm::perspective(
            glm::radians(45.0f),
            800.0f / 600.0f,
            0.1f,
            100.0f
        );
// Capture mouse cursor for camera control
glfwSetInputMode(
    window.getNativeWindow(),
    GLFW_CURSOR,
    GLFW_CURSOR_DISABLED
);

        // Enable depth testing
        glEnable(GL_DEPTH_TEST);

        // 7. Main rendering loop
        // Camera movement timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// 7. Main rendering loop
while (!window.shouldClose())
{
    // Calculate time between frames
    float currentFrame = static_cast<float>(glfwGetTime());

    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;
// Camera movement speed
float cameraSpeed = 2.5f * deltaTime;

// Get the right direction
glm::vec3 cameraRight = glm::normalize(
    glm::cross(camera.Front, camera.Up)
);

// Move forward
if (glfwGetKey(window.getNativeWindow(), GLFW_KEY_W) == GLFW_PRESS)
{
    camera.Position += camera.Front * cameraSpeed;
}

// Move backward
if (glfwGetKey(window.getNativeWindow(), GLFW_KEY_S) == GLFW_PRESS)
{
    camera.Position -= camera.Front * cameraSpeed;
}

// Move left
if (glfwGetKey(window.getNativeWindow(), GLFW_KEY_A) == GLFW_PRESS)
{
    camera.Position -= cameraRight * cameraSpeed;
}

// Move right
if (glfwGetKey(window.getNativeWindow(), GLFW_KEY_D) == GLFW_PRESS)
{
    camera.Position += cameraRight * cameraSpeed;
}

// Close application
if (glfwGetKey(window.getNativeWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
{
    glfwSetWindowShouldClose(window.getNativeWindow(), true);
}
            // Clear the screen
            glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            // Get current time for animation
            float currentTime =
                static_cast<float>(glfwGetTime());

            // 8. Create the model matrix
            glm::mat4 model = glm::mat4(1.0f);

            // Rotate the cube
            // Rotate around X axis
model = glm::rotate(
    model,
    currentTime,
    glm::vec3(1.0f, 0.0f, 0.0f)
);

// Rotate around Y axis
model = glm::rotate(
    model,
    currentTime,
    glm::vec3(0.0f, 1.0f, 0.0f)
);

// Rotate around Z axis
model = glm::rotate(
    model,
    currentTime * 0.5f,
    glm::vec3(0.0f, 0.0f, 1.0f)
);

            // Scale the triangle
            model = glm::scale(
                model,
                glm::vec3(0.8f, 0.8f, 0.8f)
            );

// 9. Read mouse position
double mouseX;
double mouseY;

glfwGetCursorPos(
    window.getNativeWindow(),
    &mouseX,
    &mouseY
);

// Update camera orientation
camera.processMouseMovement(
    static_cast<float>(mouseX),
    static_cast<float>(mouseY)
);

// Get updated camera view matrix
glm::mat4 view = camera.getViewMatrix();
            // 10. Activate the shader
            shader.use();

// Light position in world space
// Get current animation time
float lightTime = static_cast<float>(glfwGetTime());

// Animate light position in a circular path
glm::vec3 lightPos(
    2.0f * cos(lightTime),
    1.5f,
    2.0f * sin(lightTime)
);

// Light color
glm::vec3 lightColor(1.0f, 1.0f, 1.0f);

// Cube surface color
glm::vec3 objectColor(1.0f, 0.5f, 0.2f);

// Upload lighting uniforms
shader.setVec3("lightPos", lightPos);
shader.setVec3("lightColor", lightColor);
shader.setVec3("objectColor", objectColor);

// Upload camera position
shader.setVec3("viewPos", camera.Position);

            // Upload transformation matrices
            shader.setMat4("model", model);
            shader.setMat4("view", view);
            shader.setMat4("projection", projection);

            // 11. Draw the triangle
            renderer.draw();

// Render the visible light source
glm::mat4 lightModel = glm::mat4(1.0f);

// Position the light cube
lightModel = glm::translate(
    lightModel,
    lightPos
);

// Make the light cube smaller
lightModel = glm::scale(
    lightModel,
    glm::vec3(0.15f, 0.15f, 0.15f)
);

// Activate light shader
lightShader.use();

// Upload light color
lightShader.setVec3("lightColor", lightColor);

// Upload transformation matrices
lightShader.setMat4("model", lightModel);
lightShader.setMat4("view", view);
lightShader.setMat4("projection", projection);

// Draw light cube
lightRenderer.draw();


            // 12. Update the window
            window.swapBuffers();
            window.pollEvents();
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "ERROR: " << e.what() << '\n';
        return -1;
    }

    std::cout << "MiniRenderer closed successfully.\n";

    return 0;
}

