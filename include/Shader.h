#pragma once

#include <string>
#include <glad/gl.h>
#include <glm/glm.hpp>

class Shader
{
public:
    GLuint ID = 0;

    Shader(
        const std::string& vertexPath,
        const std::string& fragmentPath
    );

    ~Shader();

    void use() const;

    void setMat4(
        const std::string& name,
        const glm::mat4& matrix
    ) const;

void setVec3(
    const std::string& name,
    const glm::vec3& value
) const;

void setFloat(
    const std::string& name,
    float value
) const;

void setInt(
    const std::string& name,
    int value
) const;

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
};
