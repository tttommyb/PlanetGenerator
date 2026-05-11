cmake_minimum_required(VERSION 3.10)
project(OpenGLTemplate)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(
    external/glad/include
    external/glm
    external/imgui
    external/imgui/backends
    external/stb
    src
)

# GLFW
add_subdirectory(external/glfw)

# GLAD
add_library(glad 
    external/glad/src/glad.c
    src/Shader.h
    src/stb_image.cpp
    src/Sphere.cpp
    src/Sphere.h
)
target_include_directories(glad PUBLIC external/glad/include)

# ImGui core
set(IMGUI_SOURCES
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_demo.cpp # optional
)

# ImGui backends
set(IMGUI_BACKENDS
    external/imgui/backends/imgui_impl_glfw.cpp
    external/imgui/backends/imgui_impl_opengl3.cpp
)

add_library(imgui STATIC ${IMGUI_SOURCES} ${IMGUI_BACKENDS})
target_include_directories(imgui PUBLIC external/imgui external/imgui/backends)
target_link_libraries(imgui PUBLIC glfw)

# Source files
file(GLOB SRC src/*.cpp)

add_executable(${PROJECT_NAME} ${SRC} src/Shader.h src/stb_image.cpp src/Sphere.cpp src/Sphere.h)

# Link everything
target_link_libraries(${PROJECT_NAME} glfw glad imgui)
