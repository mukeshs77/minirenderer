#pragma once

#include <string>
#include <glad/gl.h>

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

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
};
