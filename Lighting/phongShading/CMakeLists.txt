cmake_minimum_required(VERSION 3.28)
project(PhongShading)

add_executable(project)
target_sources(project 
    PRIVATE
        src/main.cpp
        src/Camera.cpp
        src/Shader.cpp
	src/Axis.cpp
)
target_include_directories(project PRIVATE include)

find_package(OpenGL REQUIRED)
add_subdirectory(thirdparty)

add_custom_target(copy_assets
    COMMAND ${CMAKE_COMMAND} -P ${CMAKE_CURRENT_LIST_DIR}/cmake/copy_assets.cmake)
add_dependencies(project copy_assets)

target_link_libraries(project
    PRIVATE 
        glad
        glfw
        stb-image
        glm
        OpenGL::GL
)
