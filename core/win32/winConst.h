//
// Created by xinitrix on 02.09.2026.
//

#ifndef WIN32_CONST_H
#define WIN32_CONST_H

#ifndef WIN_CONSTS_H
#define WIN_CONSTS_H

#include <stdint.h>

#define WM_DESTROY       0x0002u
#define WM_SIZE          0x0005u
#define WM_KEYDOWN       0x0100u
#define WM_MOUSEMOVE     0x0200u
#define WM_LBUTTONDOWN   0x0201u

#define WS_OVERLAPPED       0x00000000UL
#define WS_CAPTION          0x00C00000UL
#define WS_SYSMENU          0x00080000UL
#define WS_THICKFRAME       0x00040000UL
#define WS_MINIMIZEBOX      0x00020000UL
#define WS_MAXIMIZEBOX      0x00010000UL

#define WS_OVERLAPPEDWINDOW \
    (WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | \
     WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX)

#define WS_VISIBLE         0x10000000UL
#define CW_USEDEFAULT      ((int)0x80000000)
#define PM_REMOVE          0x0001u

#define GL_DEPTH_BUFFER_BIT 0x00000100u
#define GL_COLOR_BUFFER_BIT 0x00004000u

/* Word extraction */
#define LOWORD(value) \
    ((uint16_t)((uintptr_t)(value) & 0xFFFFu))

#define HIWORD(value) \
    ((uint16_t)(((uintptr_t)(value) >> 16) & 0xFFFFu))

#endif

#endif //WIN32_CONST_H
