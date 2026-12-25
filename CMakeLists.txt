
cmake_minimum_required(VERSION 3.16)

project(MiniRenderer LANGUAGES C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)
find_package(glm CONFIG REQUIRED)
add_executable(MiniRenderer
    src/main.cpp
    src/Window.cpp
    src/Shader.cpp
    src/Renderer.cpp
    src/Camera.cpp
    external/glad/src/gl.c
)

target_include_directories(MiniRenderer PRIVATE
    include
    external/glad/include
)

target_link_libraries(MiniRenderer PRIVATE
    glfw
    OpenGL::GL
    glm::glm
    ${CMAKE_DL_LIBS}
)

target_compile_definitions(MiniRenderer PRIVATE
    SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets/shaders"
)


