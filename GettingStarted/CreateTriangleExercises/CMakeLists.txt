cmake_minimum_required(VERSION 3.28)

set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "d0edc3af-4c50-42ea-a356-e2862fe7a444")
project(CreateTriangleExercises)

#third party libaries(glfw, glad)
add_subdirectory(thirdparty)

find_package(OpenGL REQUIRED)

add_executable(my_app)
target_sources(my_app PRIVATE src/main.cpp)
target_link_libraries(my_app
    PRIVATE 
        glfw
        glad
        OpenGL::GL)