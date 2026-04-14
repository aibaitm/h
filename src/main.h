#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// GLAD 必须在 GLFW 之前包含
#include <glad/glad.h>
#include <GLFW/glfw3.h>

// 引入 cglm - 高性能 OpenGL 数学库
#include <cglm/cglm.h>

// 窗口初始尺寸
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define WINDOW_TITLE "OpenGL + GLFW + GLAD 测试窗口"

// 函数声明
bool init_glfw(void);
GLFWwindow *create_window(int width, int height, const char *title);
bool init_glad(void);
void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void process_input(GLFWwindow *window);
void cleanup(void);

// 全局变量（在 main.c 中定义）
extern GLFWwindow *g_window;

#endif