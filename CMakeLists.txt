cmake_minimum_required(VERSION 3.28)
project(h)

# 1. 引入 FetchContent 模块
include(FetchContent)

# 2. 声明如何获取 cglm
FetchContent_Declare(
    cglm
    GIT_REPOSITORY https://github.com/recp/cglm.git
    GIT_TAG        v0.9.6   # 指定一个稳定版本
)

# 3. 让 CMake 下载并构建 cglm
FetchContent_MakeAvailable(cglm)

# 4. 查找 GLFW（保持不变）
find_package(glfw3 REQUIRED)

# 5. 创建可执行文件
add_executable(
    h
    main.c
    main.h
    external/glad/src/glad.c
)

# 6. 添加头文件路径
target_include_directories(h PRIVATE external/glad/include)

# 7. 链接库（cglm 是一个 CMake 目标，直接写名字即可）
target_link_libraries(h PRIVATE glfw cglm m)
