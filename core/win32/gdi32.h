//
// Created by xinitrix on 02.09.2026.
//

#ifndef MINIMALGL_GDI32_H
#define MINIMALGL_GDI32_H
#include "winTYPES.h"

__declspec(dllimport) int WINAPI ChoosePixelFormat(
    HDC,
    PIXELFORMATDESCRIPTOR*
);
__declspec(dllimport) BOOL WINAPI SetPixelFormat(
    HDC,
    int,
    PIXELFORMATDESCRIPTOR*
);
__declspec(dllimport) int WINAPI DescribePixelFormat(
    HDC,
    int,
    size_t,
    PIXELFORMATDESCRIPTOR*
);

__declspec(dllimport) BOOL WINAPI SwapBuffers(
  HDC unnamedParam1
);

#endif //MINIMALGL_GDI32_H
