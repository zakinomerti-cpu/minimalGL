//
// Created by xinitrix on 01.09.2026.
//

#ifndef MINIMALENGINE_SHADER_H
#define MINIMALENGINE_SHADER_H

typedef struct shader {
    char vPath[256];
    char fPath[256];
    char vertexShader[4096];
    char fragmentShader[4096];
    unsigned int shaderProgram;
    char isEnabled;
} shader_t;

shader_t shader_create(const char* vPath, const char* fPath);
void shader_use(shader_t* shader);
void delete_shader(shader_t* shader);
#endif //MINIMALENGINE_SHADER_H
