#include "main.h"

// 全局窗口指针
GLFWwindow *g_window = NULL;

// 窗口大小改变时的回调函数
void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
  // 设置 OpenGL 视口大小，匹配新的窗口尺寸
  glViewport(0, 0, width, height);
  printf("窗口大小改变: %d x %d\n", width, height);
}

// 初始化 GLFW
bool init_glfw(void)
{
  printf("正在初始化 GLFW...\n");

  if (!glfwInit())
  {
    printf("错误: GLFW 初始化失败\n");
    return false;
  }

  // 设置 OpenGL 版本 (3.3 Core Profile)
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  // 在 macOS 上需要这行
#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  printf("GLFW 初始化成功 (版本: %s)\n", glfwGetVersionString());
  return true;
}

// 创建窗口
GLFWwindow *create_window(int width, int height, const char *title)
{
  printf("正在创建窗口 (%d x %d)...\n", width, height);

  GLFWwindow *window = glfwCreateWindow(width, height, title, NULL, NULL);
  if (!window)
  {
    printf("错误: 窗口创建失败\n");
    glfwTerminate();
    return NULL;
  }

  // 设置当前上下文
  glfwMakeContextCurrent(window);

  // 设置窗口大小改变的回调
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  printf("窗口创建成功\n");
  return window;
}

// 初始化 GLAD (加载 OpenGL 函数指针)
bool init_glad(void)
{
  printf("正在初始化 GLAD...\n");

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
  {
    printf("错误: GLAD 初始化失败\n");
    return false;
  }

  printf("GLAD 初始化成功\n");
  printf("OpenGL 厂商:   %s\n", glGetString(GL_VENDOR));
  printf("OpenGL 渲染器: %s\n", glGetString(GL_RENDERER));
  printf("OpenGL 版本:   %s\n", glGetString(GL_VERSION));
  printf("GLSL 版本:     %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));

  return true;
}

// 处理键盘输入
void process_input(GLFWwindow *window)
{
  // 按 ESC 键关闭窗口
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
  {
    printf("ESC 键按下，关闭窗口\n");
    glfwSetWindowShouldClose(window, true);
  }

  // 按 R 键切换背景色为红色调
  static bool red_mode = false;
  if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
  {
    red_mode = !red_mode;
    printf("背景色模式切换: %s\n", red_mode ? "红色调" : "青色调");
  }

  // 按 G 键切换背景色为绿色调
  if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS)
  {
    glClearColor(0.2f, 0.6f, 0.2f, 1.0f);
  }

  // 按 B 键切换背景色为蓝色调
  if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS)
  {
    glClearColor(0.2f, 0.3f, 0.8f, 1.0f);
  }
}

// 清理资源
void cleanup(void)
{
  printf("正在清理资源...\n");
  glfwTerminate();
  printf("程序正常退出\n");
}

// 主函数
int main(void)
{
  printf("========================================\n");
  printf("   OpenGL + GLFW + GLAD + CGLM 测试程序\n");
  printf("========================================\n\n");

  // 演示 cglm 功能
  printf("--- CGLM 数学库演示 ---\n");
  
  // 1. 向量运算
  vec3 position = {1.0f, 2.0f, 3.0f};
  vec3 direction = {0.5f, 0.5f, 0.0f};
  vec3 result;
  
  glm_vec3_add(position, direction, result);
  printf("向量加法: (%.2f, %.2f, %.2f) + (%.2f, %.2f, %.2f) = (%.2f, %.2f, %.2f)\n",
         position[0], position[1], position[2],
         direction[0], direction[1], direction[2],
         result[0], result[1], result[2]);
  
  float length = glm_vec3_norm(direction);
  printf("向量长度: %.4f\n", length);
  
  // 2. 矩阵运算
  mat4 model = GLM_MAT4_IDENTITY_INIT;
  mat4 view = GLM_MAT4_IDENTITY_INIT;
  mat4 projection = GLM_MAT4_IDENTITY_INIT;
  
  // 创建透视投影矩阵
  glm_perspective(glm_rad(45.0f), (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT, 0.1f, 100.0f, projection);
  printf("投影矩阵已创建\n");
  
  // 创建视图矩阵（相机位置）
  vec3 eye = {0.0f, 0.0f, 5.0f};
  vec3 center = {0.0f, 0.0f, 0.0f};
  vec3 up = {0.0f, 1.0f, 0.0f};
  glm_lookat(eye, center, up, view);
  printf("视图矩阵已创建\n");
  
  // 模型矩阵 - 旋转
  glm_rotate(model, glm_rad(45.0f), (vec3){0.0f, 1.0f, 0.0f});
  printf("模型矩阵已旋转 45 度\n");
  
  printf("------------------------\n\n");

  // 1. 初始化 GLFW
  if (!init_glfw())
  {
    return -1;
  }

  // 2. 创建窗口
  g_window = create_window(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
  if (!g_window)
  {
    return -1;
  }

  // 3. 初始化 GLAD
  if (!init_glad())
  {
    return -1;
  }

  // 4. 设置 OpenGL 视口
  glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

  // 5. 设置初始背景色 (深青色)
  glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

  printf("\n========================================\n");
  printf("操作说明:\n");
  printf("  ESC      - 退出程序\n");
  printf("  R        - 红色调背景\n");
  printf("  G        - 绿色调背景\n");
  printf("  B        - 蓝色调背景\n");
  printf("========================================\n\n");

  // 6. 主渲染循环
  printf("进入主渲染循环...\n");
  int frame_count = 0;

  while (!glfwWindowShouldClose(g_window))
  {
    // 处理输入
    process_input(g_window);

    // 每 300 帧输出一次状态（避免刷屏）
    if (++frame_count % 300 == 0)
    {
      printf("程序运行中... (已渲染 %d 帧)\n", frame_count);
    }

    // 用当前设置的颜色清屏
    glClear(GL_COLOR_BUFFER_BIT);

    // 这里可以添加你的 OpenGL 绘制代码
    // 例如：绘制三角形、加载纹理等

    // 交换缓冲区并处理事件
    glfwSwapBuffers(g_window);
    glfwPollEvents();
  }

  printf("渲染循环结束，共渲染 %d 帧\n", frame_count);

  // 7. 清理
  cleanup();
  return 0;
}