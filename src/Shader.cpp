
#include "Shader.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>

#include <glm/gtc/type_ptr.hpp>

// Read shader file
static std::string readShaderFile(const std::string& filePath)
{
    std::ifstream file(filePath);

    if (!file.is_open())
    {
        throw std::runtime_error(
            "Failed to open shader file: " + filePath
        );
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

// Compile shader
static GLuint compileShader(
    const std::string& source,
    GLenum shaderType
)
{
    GLuint shader = glCreateShader(shaderType);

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

// Shader constructor
Shader::Shader(
    const std::string& vertexPath,
    const std::string& fragmentPath
)
{
    std::string vertexCode = readShaderFile(vertexPath);
    std::string fragmentCode = readShaderFile(fragmentPath);

    GLuint vertexShader = 0;
    GLuint fragmentShader = 0;
    GLuint program = 0;

    try
    {
        // Compile vertex shader
        vertexShader = compileShader(
            vertexCode,
            GL_VERTEX_SHADER
        );

        // Compile fragment shader
        fragmentShader = compileShader(
            fragmentCode,
            GL_FRAGMENT_SHADER
        );

        // Create shader program
        program = glCreateProgram();

        glAttachShader(program, vertexShader);
        glAttachShader(program, fragmentShader);

        glLinkProgram(program);

        GLint success;
        glGetProgramiv(program, GL_LINK_STATUS, &success);

        if (!success)
        {
            char infoLog[1024];

            glGetProgramInfoLog(
                program,
                sizeof(infoLog),
                nullptr,
                infoLog
            );

            throw std::runtime_error(
                std::string("Shader linking failed:\n") + infoLog
            );
        }

        ID = program;

        std::cout << "Shader linked successfully!\n";
    }
    catch (...)
    {
        if (program)
            glDeleteProgram(program);

        if (vertexShader)
            glDeleteShader(vertexShader);

        if (fragmentShader)
            glDeleteShader(fragmentShader);

        throw;
    }

    // Clean up individual shaders
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

// Activate shader
void Shader::use() const
{
    glUseProgram(ID);
}

// Upload 4x4 matrix to shader
void Shader::setMat4(
    const std::string& name,
    const glm::mat4& matrix
) const
{
    GLint location = glGetUniformLocation(
        ID,
        name.c_str()
    );

    if (location == -1)
    {
        std::cerr << "ERROR: Uniform not found: "
                  << name << '\n';

        return;
    }

    glUniformMatrix4fv(
        location,
        1,
        GL_FALSE,
        glm::value_ptr(matrix)
    );
}

void Shader::setVec3(
    const std::string& name,
    const glm::vec3& value
) const
{
    GLint location = glGetUniformLocation(ID, name.c_str());

    if (location == -1)
    {
        std::cerr << "ERROR: Uniform not found: "
                  << name << '\n';
        return;
    }

    glUniform3fv(
        location,
        1,
        &value[0]
    );
}

void Shader::setFloat(
    const std::string& name,
    float value
) const

{
    GLint location = glGetUniformLocation(ID, name.c_str());

    if (location == -1)
    {
        std::cerr << "ERROR: Uniform not found: "
                  << name << '\n';
        return;
    }

    glUniform1f(location, value);
}
void Shader::setInt(
    const std::string& name,
    int value
) const
{
    glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}

// Shader destructor
Shader::~Shader()
{
    if (ID)
    {
        glDeleteProgram(ID);
        ID = 0;
    }
}

