cmake_minimum_required(VERSION 3.28)
project(Transformations)

find_package(OpenGL REQUIRED)
add_subdirectory(thirdparty)

add_executable(project)
target_sources(
    project
        PRIVATE 
            src/main.cpp
            src/shader.cpp
)
target_include_directories(project PRIVATE include)

target_link_libraries(project
    PRIVATE
        glfw
        glad
        stb-image
        glm
        OpenGL::GL)

#copy glsl files and texture files in build directory
add_custom_command(
    TARGET project POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/shaders
            ${CMAKE_BINARY_DIR}/shaders

    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/textures
            ${CMAKE_BINARY_DIR}/textures
)