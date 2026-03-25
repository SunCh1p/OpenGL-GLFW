cmake_minimum_required(VERSION 3.28)
project(Textures)

add_subdirectory(thirdparty)
find_package(OpenGL REQUIRED)

add_executable(my_app)
target_include_directories(my_app 
    PRIVATE
        include
)
target_sources(my_app
    PRIVATE
        src/main.cpp
        src/shader.cpp
)
target_link_libraries(my_app
    PRIVATE
        glfw
        glad
        OpenGL::GL
)

add_custom_command(
    TARGET my_app POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/shaders
            ${CMAKE_BINARY_DIR}/shaders

    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/textures
            ${CMAKE_BINARY_DIR}/textures
)
