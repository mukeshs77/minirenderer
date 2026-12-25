
#include "Camera.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>

Camera::Camera()
{
    Position = glm::vec3(0.0f, 0.0f, 3.0f);

    Front = glm::vec3(0.0f, 0.0f, -1.0f);

    Up = glm::vec3(0.0f, 1.0f, 0.0f);

    Yaw = -90.0f;
    Pitch = 0.0f;

    lastX = 400.0f;
    lastY = 300.0f;

    firstMouse = true;

    mouseSensitivity = 0.1f;
}

glm::mat4 Camera::getViewMatrix() const
{
    return glm::lookAt(
        Position,
        Position + Front,
        Up
    );
}

glm::vec3 Camera::getHorizontalFront() const
{
    glm::vec3 flatFront(Front.x, 0.0f, Front.z);
    float len = glm::length(flatFront);
    if (len < 0.0001f)
    {
        return glm::vec3(0.0f, 0.0f, -1.0f);
    }
    return flatFront / len;
}


void Camera::processMouseMovement(float xpos, float ypos)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xOffset = xpos - lastX;
    float yOffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    xOffset *= mouseSensitivity;
    yOffset *= mouseSensitivity;

    Yaw += xOffset;
    Pitch += yOffset;

    // Prevent excessive vertical rotation
    if (Pitch > 89.0f)
        Pitch = 89.0f;

    if (Pitch < -89.0f)
        Pitch = -89.0f;

    updateCameraVectors();
}

void Camera::updateCameraVectors()
{
    glm::vec3 direction;

    direction.x = cos(glm::radians(Yaw)) *
                  cos(glm::radians(Pitch));

    direction.y = sin(glm::radians(Pitch));

    direction.z = sin(glm::radians(Yaw)) *
                  cos(glm::radians(Pitch));

    Front = glm::normalize(direction);

    // Recalculate the camera's right and up vectors
    glm::vec3 right = glm::normalize(
        glm::cross(Front, glm::vec3(0.0f, 1.0f, 0.0f))
    );

    Up = glm::normalize(glm::cross(right, Front));
}
