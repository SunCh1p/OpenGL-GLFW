cmake_minimum_required(VERSION 3.23)
project(CreateWindow)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#add glfw
add_subdirectory(glfw-3.4)

#add glad
add_subdirectory(glad)

find_package(OpenGL REQUIRED)

add_executable(CreateWindowApp)
target_sources(CreateWindowApp PRIVATE src/main.cpp)
#describe relationships between targets
target_link_libraries(CreateWindowApp PRIVATE glfw glad OpenGL::GL)