#include "shader.h"
#include <stdio.h>
#include <stdlib.h>

// 从文件读取着色器源码
static char* read_file(const char* filepath) {
    FILE* file = fopen(filepath, "rb");
    if (!file) {
        printf("Error: Could not open file: %s\n", filepath);
        return NULL;
    }
    
    // 获取文件大小
    fseek(file, 0, SEEK_END);
    long filesize = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    // 分配内存并读取
    char* buffer = (char*)malloc(filesize + 1);
    if (!buffer) {
        fclose(file);
        return NULL;
    }
    
    fread(buffer, 1, filesize, file);
    buffer[filesize] = '\0';
    fclose(file);
    
    return buffer;
}

// 创建着色器程序
Shader shader_create(const char* vertexPath, const char* fragmentPath) {
    Shader shader;
    
    // 读取着色器源码
    char* vertexCode = read_file(vertexPath);
    char* fragmentCode = read_file(fragmentPath);
    
    if (!vertexCode || !fragmentCode) {
        printf("Error: Failed to read shader files\n");
        shader.ID = 0;
        return shader;
    }
    
    // 编译顶点着色器
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, (const char**)&vertexCode, NULL);
    glCompileShader(vertexShader);
    
    // 检查编译错误
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        printf("Error: Vertex shader compilation failed:\n%s\n", infoLog);
    }
    
    // 编译片段着色器
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, (const char**)&fragmentCode, NULL);
    glCompileShader(fragmentShader);
    
    // 检查编译错误
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        printf("Error: Fragment shader compilation failed:\n%s\n", infoLog);
    }
    
    // 链接着色器程序
    shader.ID = glCreateProgram();
    glAttachShader(shader.ID, vertexShader);
    glAttachShader(shader.ID, fragmentShader);
    glLinkProgram(shader.ID);
    
    // 检查链接错误
    glGetProgramiv(shader.ID, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shader.ID, 512, NULL, infoLog);
        printf("Error: Shader program linking failed:\n%s\n", infoLog);
    }
    
    // 删除着色器对象(已链接到程序,不再需要)
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    
    // 释放内存
    free(vertexCode);
    free(fragmentCode);
    
    printf("Shader program created successfully (ID: %u)\n", shader.ID);
    return shader;
}

// 使用着色器程序
void shader_use(Shader* shader) {
    glUseProgram(shader->ID);
}

// 删除着色器程序
void shader_delete(Shader* shader) {
    glDeleteProgram(shader->ID);
}

// 设置 mat4 uniform
void shader_set_mat4(Shader* shader, const char* name, mat4 value) {
    int location = glGetUniformLocation(shader->ID, name);
    if (location == -1) {
        printf("Warning: Uniform '%s' not found in shader program\n", name);
        return;
    }
    glUniformMatrix4fv(location, 1, GL_FALSE, (float*)value);
}

// 设置 vec2 uniform
void shader_set_vec2(Shader* shader, const char* name, vec2 value) {
    int location = glGetUniformLocation(shader->ID, name);
    if (location == -1) {
        printf("Warning: Uniform '%s' not found in shader program\n", name);
        return;
    }
    glUniform2fv(location, 1, (float*)value);
}

// 设置 float uniform
void shader_set_float(Shader* shader, const char* name, float value) {
    int location = glGetUniformLocation(shader->ID, name);
    if (location == -1) {
        printf("Warning: Uniform '%s' not found in shader program\n", name);
        return;
    }
    glUniform1f(location, value);
}
