
#include "Shader.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

// Read shader source from a file
static std::string readFile(const std::string& path)
{
    std::ifstream file(path);

    if (!file.is_open())
    {
        throw std::runtime_error(
            "Failed to open shader: " + path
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

    const char* sourceCode = source.c_str();

    glShaderSource(shader, 1, &sourceCode, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char infoLog[1024];

        glGetShaderInfoLog(
            shader,
            sizeof(infoLog),
            nullptr,
            infoLog
        );

        glDeleteShader(shader);

        throw std::runtime_error(
            std::string("Shader compilation failed:\n") + infoLog
        );
    }

    return shader;
}

// Constructor: load, compile and link shaders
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

        GLint success;
        glGetProgramiv(ID, GL_LINK_STATUS, &success);

        if (!success)
        {
            char infoLog[1024];

            glGetProgramInfoLog(
                ID,
                sizeof(infoLog),
                nullptr,
                infoLog
            );

            throw std::runtime_error(
                std::string("Shader linking failed:\n") + infoLog
            );
        }

        std::cout << "Shader program linked successfully!\n";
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

// Release GPU program
Shader::~Shader()
{
    if (ID)
        glDeleteProgram(ID);
}
