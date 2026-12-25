
#include "Renderer.h"

Renderer::Renderer(const float* vertices, std::size_t vertexCount)
{
    m_vertexCount = static_cast<GLsizei>(vertexCount);

    // Generate Vertex Array Object and Vertex Buffer Object
    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);

    // Bind VAO
    glBindVertexArray(m_VAO);

    // Upload vertex data
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertexCount * 6 * sizeof(float),
        vertices,
        GL_STATIC_DRAW
    );

    // Attribute 0: Vertex position
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        6 * sizeof(float),
        (void*)0
    );

    glEnableVertexAttribArray(0);

    // Attribute 1: Vertex normal
    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        6 * sizeof(float),
        (void*)(3 * sizeof(float))
    );

    glEnableVertexAttribArray(1);

    // Unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

Renderer::~Renderer()
{
    glDeleteVertexArrays(1, &m_VAO);
    glDeleteBuffers(1, &m_VBO);
}

void Renderer::draw() const
{
    glBindVertexArray(m_VAO);

    glDrawArrays(
        GL_TRIANGLES,
        0,
        m_vertexCount
    );

    glBindVertexArray(0);
}
