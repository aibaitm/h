cmake_minimum_required(VERSION 3.28)
project(h)


add_subdirectory(external/cglm)

find_package(glfw3 REQUIRED)

add_executable(h
    src/main.c
    src/main.h
    src/shader.c
    src/shader.h
    external/glad/src/glad.c
)

target_include_directories(h PRIVATE external/glad/include)
target_link_libraries(h PRIVATE glfw cglm m)
