#ifndef MAIN_H
#define MAIN_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>
#include "shader.h"

// 窗口尺寸
#define WINDOW_WIDTH 600
#define WINDOW_HEIGHT 600

// 顶点数据 - 正方形（两个三角形组成）
static float vertices[] = {
    // 第一个三角形
    -0.5f, -0.5f, 0.0f, // 左下角
    0.5f, -0.5f, 0.0f,  // 右下角
    0.5f, 0.5f, 0.0f,   // 右上角

    // 第二个三角形
    -0.5f, -0.5f, 0.0f, // 左下角
    0.5f, 0.5f, 0.0f,   // 右上角
    -0.5f, 0.5f, 0.0f   // 左上角
};

#endif // MAIN_H
