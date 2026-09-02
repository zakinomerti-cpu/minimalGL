//
// Created by xinitrix on 02.09.2026.
//

#ifndef MINIMALGL_OPENGL32_H
#define MINIMALGL_OPENGL32_H
#include "winTypes.h"


__declspec(dllimport) HGLRC WINAPI wglCreateContext(HDC);
__declspec(dllimport) BOOL WINAPI wglMakeCurrent(HDC,HGLRC);
__declspec(dllimport) void WINAPI glClear(
    uint32_t mask
);
__declspec(dllimport) void WINAPI glClearColor(
    float red,
    float green,
    float blue,
    float alpha
);
__declspec(dllimport) void WINAPI glViewport(
    int x,
    int y,
    int width,
    int height
);

#define GL_TRIANGLES 0x0004
__declspec(dllimport) void WINAPI glBegin(
    uint32_t mode
);
__declspec(dllimport) void WINAPI glEnd(void);
void WINAPI glVertex3f(
    float x,
    float y,
    float z
);
__declspec(dllimport) void WINAPI glPushMatrix(void);
__declspec(dllimport) void WINAPI glPopMatrix(void);
__declspec(dllimport) void WINAPI glTranslatef(
    float x,
    float y,
    float z
);
__declspec(dllimport) void WINAPI glRotatef(
    float angle,
    float x,
    float y,
    float z
);
__declspec(dllimport) void WINAPI glScalef(
    float x,
    float y,
    float z
);

#endif //MINIMALGL_OPENGL32_H
