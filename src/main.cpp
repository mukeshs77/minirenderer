#include <iostream>
#include <exception>
#include <string>
#include <vector>
#include <cmath>
	
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Window.h"
#include "Shader.h"
#include "Renderer.h"
#include "Camera.h"

struct ArenaBox
{
    glm::vec3 position;
    glm::vec3 scale;
    glm::vec3 color;
    bool glow = false;
};

static void drawBox(
    const Shader& shader,
    const Renderer& renderer,
    const ArenaBox& box,
    const glm::mat4& view,
    const glm::mat4& projection,
    const glm::vec3& lightPos,
    const glm::vec3& lightColor,
    const glm::vec3& viewPos
)
{
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, box.position);
    model = glm::scale(model, box.scale);

    shader.use();
    shader.setVec3("lightPos", lightPos);
    shader.setVec3("lightColor", lightColor);
        // Swings between 0.7 and 1.0 over time
    float pulse = 0.85f + 0.15f * std::sin(static_cast<float>(glfwGetTime()) * 2.0f);
    shader.setVec3("objectColor", box.glow ? box.color * pulse : box.color);
    shader.setVec3("viewPos", viewPos);
    shader.setMat4("model", model);
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);
    shader.setInt("isGlowing", box.glow ? 1 : 0);
    renderer.draw();
    shader.setInt("isGlowing", 0);   // don't affect the next object
}
static std::vector<float> createCylinderVertices(int segments = 24)
{
    std::vector<float> verts;
    const float radius = 0.5f;
    const float halfHeight = 0.5f;
    const float twoPi = 6.28318530718f;

    auto pushVertex = [&](float x, float y, float z, float nx, float ny, float nz) {
        verts.push_back(x);
        verts.push_back(y);
        verts.push_back(z);
        verts.push_back(nx);
        verts.push_back(ny);
        verts.push_back(nz);
    };

    for (int i = 0; i < segments; ++i)
    {
        float a0 = (static_cast<float>(i) / segments) * twoPi;
        float a1 = (static_cast<float>(i + 1) / segments) * twoPi;

        float x0 = radius * std::cos(a0);
        float z0 = radius * std::sin(a0);
        float x1 = radius * std::cos(a1);
        float z1 = radius * std::sin(a1);

        float nx0 = std::cos(a0);
        float nz0 = std::sin(a0);
        float nx1 = std::cos(a1);
        float nz1 = std::sin(a1);

        // Side quad (2 triangles)
        pushVertex(x0, -halfHeight, z0, nx0, 0.0f, nz0);
        pushVertex(x1, -halfHeight, z1, nx1, 0.0f, nz1);
        pushVertex(x1,  halfHeight, z1, nx1, 0.0f, nz1);

        pushVertex(x1,  halfHeight, z1, nx1, 0.0f, nz1);
        pushVertex(x0,  halfHeight, z0, nx0, 0.0f, nz0);
        pushVertex(x0, -halfHeight, z0, nx0, 0.0f, nz0);

        // Top cap (+Y)
        pushVertex(0.0f, halfHeight, 0.0f, 0.0f, 1.0f, 0.0f);
        pushVertex(x1,   halfHeight, z1,   0.0f, 1.0f, 0.0f);
        pushVertex(x0,   halfHeight, z0,   0.0f, 1.0f, 0.0f);

        // Bottom cap (-Y)
        pushVertex(0.0f, -halfHeight, 0.0f, 0.0f, -1.0f, 0.0f);
        pushVertex(x0,   -halfHeight, z0,   0.0f, -1.0f, 0.0f);
        pushVertex(x1,   -halfHeight, z1,   0.0f, -1.0f, 0.0f);
    }

    return verts;
}

static void drawArch(
    const Shader& shader,
    const Renderer& cubeRenderer,
    const glm::vec3& center,
    float yawRadians,
    float spanWidth,
    float legHeight,
    float thickness,
    const glm::vec3& color,
    const glm::mat4& view,
    const glm::mat4& projection,
    const glm::vec3& lightPos,
    const glm::vec3& lightColor,
    const glm::vec3& viewPos
)
{
    const glm::mat4 archBase =
        glm::translate(glm::mat4(1.0f), center) *
        glm::rotate(glm::mat4(1.0f), yawRadians, glm::vec3(0.0f, 1.0f, 0.0f));

    const float halfSpan = spanWidth * 0.5f;
    const float archRadius = halfSpan;

    auto drawLocalCube = [&](const glm::mat4& localTransform) {
        glm::mat4 model = archBase * localTransform;

        shader.use();
        shader.setVec3("lightPos", lightPos);
        shader.setVec3("lightColor", lightColor);
        shader.setVec3("objectColor", color);
        shader.setVec3("viewPos", viewPos);
        shader.setMat4("model", model);
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        cubeRenderer.draw();
    };

    // Left and right vertical pillars (bottom at y = 0 in arch local space)
    glm::mat4 leftPillar =
        glm::translate(glm::mat4(1.0f), glm::vec3(-halfSpan, legHeight * 0.5f, 0.0f)) *
        glm::scale(glm::mat4(1.0f), glm::vec3(thickness, legHeight, thickness));
    drawLocalCube(leftPillar);

    glm::mat4 rightPillar =
        glm::translate(glm::mat4(1.0f), glm::vec3(halfSpan, legHeight * 0.5f, 0.0f)) *
        glm::scale(glm::mat4(1.0f), glm::vec3(thickness, legHeight, thickness));
    drawLocalCube(rightPillar);

    // Segmented semicircular top span
    const int segments = 9;
    const float pi = 3.14159265359f;
    const float arcLength = (pi * archRadius) / static_cast<float>(segments);

    for (int i = 0; i < segments; ++i)
    {
        float t0 = (static_cast<float>(i) / segments) * pi;
        float t1 = (static_cast<float>(i + 1) / segments) * pi;
        float mid = 0.5f * (t0 + t1);

        float x = std::cos(mid) * archRadius;
        float y = legHeight + std::sin(mid) * archRadius;
        float rollAngle = mid - (pi * 0.5f);

        glm::mat4 seg =
            glm::translate(glm::mat4(1.0f), glm::vec3(x, y, 0.0f)) *
            glm::rotate(glm::mat4(1.0f), rollAngle, glm::vec3(0.0f, 0.0f, 1.0f)) *
            glm::scale(glm::mat4(1.0f), glm::vec3(arcLength * 1.15f, thickness, thickness));
        drawLocalCube(seg);
    }
}
// Is the player inside this object's footprint (seen from above)?
static bool hitsBox(const glm::vec3& pos, const ArenaBox& box)
{
    const float playerRadius = 0.35f;
    return std::abs(pos.x - box.position.x) < box.scale.x * 0.5f + playerRadius &&
           std::abs(pos.z - box.position.z) < box.scale.z * 0.5f + playerRadius;
}

// Height of the top surface of a cuboid or cylinder
static float topOf(const ArenaBox& box)
{
    return box.position.y + box.scale.y * 0.5f;
}

int main()
{
    std::cout << "Starting MiniRenderer...\n";

    try
    {
        // 1. Create the application window
        Window window(1920,1080, "MiniRenderer");

        // 2. Load the shaders
        Shader shader(
            std::string(SHADER_DIR) + "/basic.vert",
            std::string(SHADER_DIR) + "/basic.frag"
        );



        // 3. Define  vertex positions
float floorVertices[] = {
    // Positions          // Normals (upward +Y)
    -0.5f, 0.0f,  0.5f,   0.0f, 1.0f, 0.0f,
     0.5f, 0.0f,  0.5f,   0.0f, 1.0f, 0.0f,
     0.5f, 0.0f, -0.5f,   0.0f, 1.0f, 0.0f,

     0.5f, 0.0f, -0.5f,   0.0f, 1.0f, 0.0f,
    -0.5f, 0.0f, -0.5f,   0.0f, 1.0f, 0.0f,
    -0.5f, 0.0f,  0.5f,   0.0f, 1.0f, 0.0f
};

Renderer floorRenderer(floorVertices, 6);
// Unit cube (36 vertices, position + normal) for blocks and platforms
float cubeVertices[] = {
    // Front face (+Z)
    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
     0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,

    // Back face (-Z)
     0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
     0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

    // Left face (-X)
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,

    // Right face (+X)
     0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

    // Top face (+Y)
    -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,

    // Bottom face (-Y)
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f
};

Renderer cubeRenderer(cubeVertices, 36);

// Square-base pyramid (18 vertices = 6 triangles, position + normal)
// Base sits on y = 0.0f from -0.5 to +0.5; apex is at (0.0f, 1.0f, 0.0f)
float pyramidVertices[] = {
    // Front face (+Z)
    -0.5f, 0.0f,  0.5f,   0.0f,  0.4472f,  0.8944f,
     0.5f, 0.0f,  0.5f,   0.0f,  0.4472f,  0.8944f,
     0.0f, 1.0f,  0.0f,   0.0f,  0.4472f,  0.8944f,

    // Right face (+X)
     0.5f, 0.0f,  0.5f,   0.8944f, 0.4472f,  0.0f,
     0.5f, 0.0f, -0.5f,   0.8944f, 0.4472f,  0.0f,
     0.0f, 1.0f,  0.0f,   0.8944f, 0.4472f,  0.0f,

    // Back face (-Z)
     0.5f, 0.0f, -0.5f,   0.0f,  0.4472f, -0.8944f,
    -0.5f, 0.0f, -0.5f,   0.0f,  0.4472f, -0.8944f,
     0.0f, 1.0f,  0.0f,   0.0f,  0.4472f, -0.8944f,

    // Left face (-X)
    -0.5f, 0.0f, -0.5f,  -0.8944f, 0.4472f,  0.0f,
    -0.5f, 0.0f,  0.5f,  -0.8944f, 0.4472f,  0.0f,
     0.0f, 1.0f,  0.0f,  -0.8944f, 0.4472f,  0.0f,

    // Bottom face (-Y)
    -0.5f, 0.0f, -0.5f,   0.0f, -1.0f,  0.0f,
     0.5f, 0.0f, -0.5f,   0.0f, -1.0f,  0.0f,
     0.5f, 0.0f,  0.5f,   0.0f, -1.0f,  0.0f,

     0.5f, 0.0f,  0.5f,   0.0f, -1.0f,  0.0f,
    -0.5f, 0.0f,  0.5f,   0.0f, -1.0f,  0.0f,
    -0.5f, 0.0f, -0.5f,   0.0f, -1.0f,  0.0f
};

Renderer pyramidRenderer(pyramidVertices, 18);

std::vector<float> cylinderVertices = createCylinderVertices(24);
std::size_t cylinderVertexCount = cylinderVertices.size() / 6;
Renderer cylinderRenderer(cylinderVertices.data(), cylinderVertexCount);


	        // 5. Create the camera
        Camera camera;
camera.Position = glm::vec3(0.0f, 1.7f, 8.0f);

        // 6. Create the perspective projection matrix
        glm::mat4 projection = glm::perspective(
            glm::radians(45.0f),
            1920.0f / 1080.0f,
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

const glm::vec3 lightPos(0.0f, 15.0f, 0.0f);
const glm::vec3 lightColor(1.0f, 1.0f, 1.0f);

const ArenaBox arenaBoxes[] = {
    // Wide central platform
    { { 0.0f, 0.25f, -6.0f }, { 10.0f, 0.5f, 10.0f }, { 0.45f, 0.49f, 0.55f } },
    // Raised left cover block
    { { -7.0f, 1.0f, -2.0f }, { 2.5f, 2.0f, 2.5f },   { 0.25f, 0.28f, 0.33f } },
    // Tall right monolith
    { { 7.5f, 2.5f, -9.0f },  { 1.6f, 5.0f, 1.6f },   { 0.18f, 0.62f, 0.78f },true },
    // Low front-right step
    { { 4.0f, 0.4f, 2.0f },   { 4.0f, 0.8f, 2.0f },   { 0.55f, 0.58f, 0.62f } }
};

const ArenaBox arenaPyramids[] = {
    // Corner beacon pyramid (sits flush on floor y = 0.0f)
    { { -11.0f, 0.0f, -11.0f }, { 3.2f, 4.5f, 3.2f }, { 0.88f, 0.42f, 0.16f } },
    // Mid-arena marker pyramid
    { { 10.5f, 0.0f, -3.5f },  { 2.4f, 3.0f, 2.4f }, { 0.88f, 0.42f, 0.16f } },
    // Elevated beacon sitting on top of the central platform (top of platform is y = 0.5f)
    { { 0.0f, 0.5f, -6.0f },   { 2.2f, 2.0f, 2.2f }, { 0.20f, 0.78f, 0.88f },true }
};

const ArenaBox arenaCylinders[] = {
    // Sci-fi column pair flanking the central platform
    { { -6.5f, 3.0f, -10.5f }, { 2.2f, 6.0f, 2.2f }, { 0.32f, 0.36f, 0.42f } },
    { {  6.5f, 3.0f, -10.5f }, { 2.2f, 6.0f, 2.2f }, { 0.32f, 0.36f, 0.42f } },
    // Low energy-core plinth
    { { -4.5f, 0.6f,  4.0f },  { 3.0f, 1.2f, 3.0f }, { 0.16f, 0.68f, 0.82f },true }
};
// Invisible collision boxes for the arch pillars (colour is unused)
const ArenaBox archPillars[] = {
    // Front arch
    { { -4.5f,   1.75f,  1.5f },   { 0.9f, 3.5f, 0.9f }, { 0.0f, 0.0f, 0.0f } },
    { {  4.5f,   1.75f,  1.5f },   { 0.9f, 3.5f, 0.9f }, { 0.0f, 0.0f, 0.0f } },
    // Angled side arch
    { { -7.525f, 1.5f,  -7.475f }, { 0.8f, 3.0f, 0.8f }, { 0.0f, 0.0f, 0.0f } },
    { { -12.475f, 1.5f, -2.525f }, { 0.8f, 3.0f, 0.8f }, { 0.0f, 0.0f, 0.0f } }
};

float feetY = 0.0f;
float velocityY = 0.0f;
bool onGround = true;

// 7. Main rendering loop
while (!window.shouldClose())
{
    // Calculate time between frames
    float currentFrame = static_cast<float>(glfwGetTime());

    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;
// Camera movement speed
//float cameraSpeed = 2.5f * deltaTime;
// Hold Left Shift to sprint
const bool sprinting =
    glfwGetKey(window.getNativeWindow(), GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS;
float cameraSpeed = (sprinting ? 8.0f : 4.5f) * deltaTime;
// Get the right direction
const float EYE_HEIGHT = 1.7f;
const float ARENA_BOUND = 18.5f;

glm::vec3 worldUp(0.0f, 1.0f, 0.0f);
glm::vec3 flatFront = camera.getHorizontalFront();
glm::vec3 cameraRight = glm::normalize(glm::cross(flatFront, worldUp));
const glm::vec3 oldPos = camera.Position;
GLFWwindow* win = window.getNativeWindow();

if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS) camera.Position += flatFront * cameraSpeed;
if (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS) camera.Position -= flatFront * cameraSpeed;
if (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS) camera.Position -= cameraRight * cameraSpeed;
if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS) camera.Position += cameraRight * cameraSpeed;
if (glfwGetKey(win, GLFW_KEY_ESCAPE) == GLFW_PRESS)
{
    glfwSetInputMode(win, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    glfwSetWindowShouldClose(win, GLFW_TRUE);
}

camera.Position.x = glm::clamp(camera.Position.x, -ARENA_BOUND, ARENA_BOUND);
camera.Position.z = glm::clamp(camera.Position.z, -ARENA_BOUND, ARENA_BOUND);

// An object blocks you only if its top is above your feet
auto blocked = [&](const glm::vec3& p)
{
    for (const ArenaBox& b : arenaBoxes)     if (hitsBox(p, b) && topOf(b) > feetY + 0.05f) return true;
    for (const ArenaBox& b : arenaCylinders) if (hitsBox(p, b) && topOf(b) > feetY + 0.05f) return true;
    for (const ArenaBox& b : archPillars)    if (hitsBox(p, b) && topOf(b) > feetY + 0.05f) return true;
    for (const ArenaBox& b : arenaPyramids)  if (hitsBox(p, b)) return true;  // can't stand on these
    return false;
};

const glm::vec3 newPos = camera.Position;
if (blocked(glm::vec3(newPos.x, newPos.y, oldPos.z)))
    camera.Position.x = oldPos.x;
if (blocked(glm::vec3(camera.Position.x, newPos.y, newPos.z)))
    camera.Position.z = oldPos.z;

// Jump: only when standing on something
if (glfwGetKey(win, GLFW_KEY_SPACE) == GLFW_PRESS && onGround)
    velocityY = 7.0f;

// Gravity
const float dt = std::fmin(deltaTime, 0.05f);
velocityY -= 18.0f * dt;
const float nextFeetY = feetY + velocityY * dt;

// Find the highest surface underneath you
float groundY = 0.0f;
auto checkSupport = [&](const ArenaBox& b)
{
    if (hitsBox(camera.Position, b) && topOf(b) <= feetY + 0.05f && topOf(b) > groundY)
        groundY = topOf(b);
};
for (const ArenaBox& b : arenaBoxes)     checkSupport(b);
for (const ArenaBox& b : arenaCylinders) checkSupport(b);

// Land, or keep falling
onGround = nextFeetY <= groundY;
if (onGround)
{
    feetY = groundY;
    velocityY = 0.0f;
}
else
{
    feetY = nextFeetY;
}

camera.Position.y = feetY + EYE_HEIGHT;


            // Clear the screen
            glClearColor(0.04f, 0.06f, 0.10f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);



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

// Build and render the arena floor
glm::mat4 floorModel = glm::mat4(1.0f);
floorModel = glm::scale(floorModel, glm::vec3(40.0f, 1.0f, 40.0f));

shader.use();
shader.setVec3("lightPos", glm::vec3(0.0f, 15.0f, 0.0f));
shader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
shader.setVec3("objectColor", glm::vec3(0.35f, 0.38f, 0.42f));
shader.setVec3("viewPos", camera.Position);

shader.setMat4("model", floorModel);
shader.setMat4("view", view);
shader.setMat4("projection", projection);

shader.setInt("useGrid", 1);   // grid on for the floor
floorRenderer.draw();
shader.setInt("useGrid", 0);   // off for everything else

for (const ArenaBox& box : arenaBoxes)
{
    drawBox(
        shader,
        cubeRenderer,
        box,
        view,
        projection,
        lightPos,
        lightColor,
        camera.Position
    );
}

for (const ArenaBox& pyramid : arenaPyramids)
{
    drawBox(
        shader,
        pyramidRenderer,
        pyramid,
        view,
        projection,
        lightPos,
        lightColor,
        camera.Position
    );
}

for (const ArenaBox& cylinder : arenaCylinders)
{
    drawBox(
        shader,
        cylinderRenderer,
        cylinder,
        view,
        projection,
        lightPos,
        lightColor,
        camera.Position
    );
}

// Gateway arch framing the approach to the central platform
drawArch(
    shader,
    cubeRenderer,
    glm::vec3(0.0f, 0.0f, 1.5f),
    0.0f,
    9.0f,
    3.5f,
    0.9f,
    glm::vec3(0.58f, 0.62f, 0.68f),
    view,
    projection,
    lightPos,
    lightColor,
    camera.Position
);

// Angled side arch for spatial depth
drawArch(
    shader,
    cubeRenderer,
    glm::vec3(-10.0f, 0.0f, -5.0f),
    glm::radians(45.0f),
    7.0f,
    3.0f,
    0.8f,
    glm::vec3(0.20f, 0.68f, 0.82f),
    view,
    projection,
    lightPos,
    lightColor,
    camera.Position
);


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

