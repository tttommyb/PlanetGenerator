cmake_minimum_required(VERSION 3.10)
project(OpenGLTemplate)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(
    external/glad/include
    external/glm
    external/imgui
    external/stb
    src
)

# GLFW
add_subdirectory(external/glfw)

# GLAD
add_library(glad external/glad/src/glad.c   "src/Shader.h" "src/stb_image.cpp")
target_include_directories(glad PUBLIC external/glad/include)

# Source files
file(GLOB SRC src/*.cpp)

add_executable(${PROJECT_NAME} ${SRC}   "src/Shader.h" "src/stb_image.cpp")
target_link_libraries(${PROJECT_NAME} glfw glad)
