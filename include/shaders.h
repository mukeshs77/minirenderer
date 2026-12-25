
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

    // Prevent accidental copying of an OpenGL program
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
};
