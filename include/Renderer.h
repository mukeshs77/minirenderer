
#pragma once

#include <glad/gl.h>
#include <cstddef>

class Renderer
{
public:
    Renderer(const float* vertices, std::size_t vertexCount);

    ~Renderer();

    void draw() const;

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

private:
    GLuint m_VAO = 0;
    GLuint m_VBO = 0;

    GLsizei m_vertexCount = 0;
};
