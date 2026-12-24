
#include "Renderer.h"

Renderer::Renderer(
    const float* vertices,
    std::size_t vertexCount
)
{
    m_vertexCount = static_cast<GLsizei>(vertexCount);

    // Generate Vertex Array Object
    glGenVertexArrays(1, &m_VAO);

    // Generate Vertex Buffer Object
    glGenBuffers(1, &m_VBO);

    // Bind VAO
    glBindVertexArray(m_VAO);

    // Bind VBO
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

    // Upload vertex data to GPU
    glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            vertexCount * 3 * sizeof(float)
        ),
        vertices,
        GL_STATIC_DRAW
    );

    // Configure vertex attributes
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr
    );

    glEnableVertexAttribArray(0);

    // Unbind
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

// Draw operation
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

// Destructor
Renderer::~Renderer()
{
    if (m_VBO)
    {
        glDeleteBuffers(1, &m_VBO);
    }

    if (m_VAO)
    {
        glDeleteVertexArrays(1, &m_VAO);
    }
}
