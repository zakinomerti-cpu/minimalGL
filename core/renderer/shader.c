//
// Created by xinitrix on 01.09.2026.
//

#include <stddef.h>
#include "../win32/mystdlib.h"
#include "../win32/opengl32.h"

#include "shader.h"


static int isMachineInitialized = 0;
static void* oglFuncs_ptr[11];
static char* oglFuncs[] = {
    "glCreateShader",
    "glShaderSource",
    "glCompileShader",
    "glGetShaderiv",
    "glGetShaderInfoLog",
    "glCreateProgram",
    "glAttachShader",
    "glLinkProgram",
    "glDeleteShader",
    "glUseProgram",
    "glDeleteProgram"
};

static unsigned int createShaderShader(unsigned int type, const char* source) {
    void* f = oglFuncs[0];
    unsigned int shader = 0;
    shader = ((unsigned int (*)(unsigned int))f)(type);
    ((void (*)(unsigned int, int, const char*, const int*))f)(shader, 1, source, 0);

}

static int shaderMachineInit() {
    for (int i = 0; i < 11; i++) {
        void* f = NULL;
        f = wglGetProcAddress(oglFuncs[i]);
        if (!f) return -1;
        oglFuncs_ptr[i] = f;
    }
    return 0;
}

shader_t shader_create(const char* vPath, const char* fPath) {
    shader_t shader = {0};
    memcpy(shader.vPath, vPath, sizeof(vPath)-1);
    memcpy(shader.fPath, fPath, sizeof(fPath)-1);

    FILE* f;
    f = fopen(shader.vPath, "r");
    if (!f) {
        return (shader_t){0};
    }

    int c;
    int i = 0;
    while ((c = fgetc(f)) != EOF) {
        shader.vertexShader[i++] = (char)c;
    }
    shader.vertexShader[i] = 0;

    f = fopen(shader.fPath, "r");
    if (!f) {
        return (shader_t){0};
    }
    i = 0;
    while ((c = fgetc(f)) != EOF) {
        shader.fragmentShader[i++] = (char)c;
    }
    shader.fragmentShader[i] = 0;


    return shader;
}

