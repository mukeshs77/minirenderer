
#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
public:
    glm::vec3 Position;
    glm::vec3 Front;
    glm::vec3 Up;

    float Yaw;
    float Pitch;

    Camera();

    glm::mat4 getViewMatrix() const;
    glm::vec3 getHorizontalFront() const;

    void processMouseMovement(float xpos, float ypos);

private:
    float lastX;
    float lastY;

    bool firstMouse;

    float mouseSensitivity;

    void updateCameraVectors();
};
