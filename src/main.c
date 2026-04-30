#define _POSIX_C_SOURCE 199309L
#include "main.h"
#include <stdio.h>
#include <libgen.h>
#include <linux/limits.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

// 全局变量：当前窗口尺寸
static int g_window_width = WINDOW_WIDTH;
static int g_window_height = WINDOW_HEIGHT;

// 帧缓冲回调
void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
    g_window_width = width;
    g_window_height = height;
}

// 处理输入
void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

// 获取可执行文件所在目录
static void get_exe_dir(char *buf, size_t size)
{
    ssize_t len = readlink("/proc/self/exe", buf, size - 1);
    if (len != -1)
    {
        buf[len] = '\0';
        // 获取目录部分
        char *dir = dirname(buf);
        memmove(buf, dir, strlen(dir) + 1);
    }
    else
    {
        // 如果失败,使用当前目录
        strcpy(buf, ".");
    }
}

int main()
{
    // 获取可执行文件目录
    char exe_dir[PATH_MAX];
    get_exe_dir(exe_dir, sizeof(exe_dir));

    // 构建着色器路径
    char vertex_path[PATH_MAX];
    char fragment_path[PATH_MAX];
    
    // 使用云层着色器
    snprintf(vertex_path, sizeof(vertex_path), "%s/../shaders/clouds.vert", exe_dir);
    snprintf(fragment_path, sizeof(fragment_path), "%s/../shaders/clouds.frag", exe_dir);

    printf("Vertex shader path: %s\n", vertex_path);
    printf("Fragment shader path: %s\n", fragment_path);

    // 初始化GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 创建窗口
    GLFWwindow *window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Clouds Animation", NULL, NULL);
    if (!window)
    {
        printf("Failed to create GLFW window\n");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // 加载GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        printf("Failed to initialize GLAD\n");
        return -1;
    }

    // 设置视口
    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    // 创建并编译着色器
    Shader shader = shader_create(vertex_path, fragment_path);
    if (shader.ID == 0)
    {
        printf("Failed to create shader program\n");
        return -1;
    }

    // 创建全屏四边形顶点数据(覆盖整个屏幕)
    float vertices[] = {
        // 第一个三角形
        -1.0f, -1.0f, 0.0f,  // 左下角
         1.0f, -1.0f, 0.0f,  // 右下角
         1.0f,  1.0f, 0.0f,  // 右上角
        
        // 第二个三角形
        -1.0f, -1.0f, 0.0f,  // 左下角
         1.0f,  1.0f, 0.0f,  // 右上角
        -1.0f,  1.0f, 0.0f   // 左上角
    };

    // 创建顶点缓冲对象(VBO)和顶点数组对象(VAO)
    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    // 绑定VAO
    glBindVertexArray(VAO);

    // 绑定VBO并复制顶点数据
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // 设置顶点属性指针
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    // 解绑VBO和VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // 记录开始时间
    struct timespec start_time;
    clock_gettime(CLOCK_MONOTONIC, &start_time);

    // 渲染循环
    while (!glfwWindowShouldClose(window))
    {
        // 处理输入
        processInput(window);

        // 计算运行时间(秒)
        struct timespec current_time;
        clock_gettime(CLOCK_MONOTONIC, &current_time);
        float time_elapsed = (current_time.tv_sec - start_time.tv_sec) + 
                            (current_time.tv_nsec - start_time.tv_nsec) / 1e9f;

        // 清除颜色缓冲
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // 使用着色器程序
        shader_use(&shader);

        // 传递uniform变量
        vec2 resolution = {(float)g_window_width, (float)g_window_height};
        shader_set_vec2(&shader, "iResolution", resolution);
        shader_set_float(&shader, "iTime", time_elapsed);

        // 绘制全屏四边形
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // 交换缓冲并检查事件
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // 清理资源
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    shader_delete(&shader);

    // 终止GLFW
    glfwTerminate();
    return 0;
}
