34

#pragma once

#include <glad/gl.h>
#include <cstddef>

class Renderer
{
public:

    // Constructor: creates GPU buffers
    Renderer(
        const float* vertices,
        std::size_t vertexCount
    );

    // Destructor: releases GPU resources
    ~Renderer();

    // Draw the triangle
    void draw() const;

    // Prevent copying GPU resources
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

private:

    GLuint m_VAO = 0;
    GLuint m_VBO = 0;

    GLsizei m_vertexCount = 0;
};
