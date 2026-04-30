#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include <cglm/cglm.h>

// 着色器程序结构体
typedef struct {
    unsigned int ID; // 着色器程序ID
} Shader;

// 函数声明
Shader shader_create(const char* vertexPath, const char* fragmentPath);
void shader_use(Shader* shader);
void shader_delete(Shader* shader);
void shader_set_mat4(Shader* shader, const char* name, mat4 value);
void shader_set_vec2(Shader* shader, const char* name, vec2 value);
void shader_set_float(Shader* shader, const char* name, float value);

#endif // SHADER_H
