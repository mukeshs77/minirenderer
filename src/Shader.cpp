
#include "Shader.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

// Read shader source code from a file
static std::string readFile(const std::string& path)
{
    std::ifstream file(path);

    if (!file.is_open())
    {
        throw std::runtime_error(
            "Cannot open shader file: " + path
        );
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

// Compile an individual shader
static GLuint compileShader(
    GLenum type,
    const std::string& source
)
{
    GLuint shader = glCreateShader(type);

    const char* code = source.c_str();

    glShaderSource(shader, 1, &code, nullptr);
    glCompileShader(shader);

    GLint success = 0;

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char log[1024];

        glGetShaderInfoLog(
            shader,
            sizeof(log),
            nullptr,
            log
        );

        glDeleteShader(shader);

        throw std::runtime_error(
            std::string("Shader compilation error:\n") + log
        );
    }

    return shader;
}

// Shader constructor
Shader::Shader(
    const std::string& vertexPath,
    const std::string& fragmentPath
)
{
    GLuint vertexShader = 0;
    GLuint fragmentShader = 0;

    try
    {
        std::string vertexCode = readFile(vertexPath);
        std::string fragmentCode = readFile(fragmentPath);

        vertexShader = compileShader(
            GL_VERTEX_SHADER,
            vertexCode
        );

        fragmentShader = compileShader(
            GL_FRAGMENT_SHADER,
            fragmentCode
        );

        ID = glCreateProgram();

        glAttachShader(ID, vertexShader);
        glAttachShader(ID, fragmentShader);

        glLinkProgram(ID);

        GLint success = 0;

        glGetProgramiv(ID, GL_LINK_STATUS, &success);

        if (!success)
        {
            char log[1024];

            glGetProgramInfoLog(
                ID,
                sizeof(log),
                nullptr,
                log
            );

            throw std::runtime_error(
                std::string("Program linking error:\n") + log
            );
        }

        std::cout << "Shader linked successfully!\n";
    }
    catch (...)
    {
        if (vertexShader)
            glDeleteShader(vertexShader);

        if (fragmentShader)
            glDeleteShader(fragmentShader);

        if (ID)
        {
            glDeleteProgram(ID);
            ID = 0;
        }

        throw;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

// Activate shader program
void Shader::use() const
{
    glUseProgram(ID);
}

// Shader destructor
Shader::~Shader()
{
    if (ID)
    {
        glDeleteProgram(ID);
    }
}

