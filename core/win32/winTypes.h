//
// Created by xinitrix on 02.09.2026.
//
//#include <windows.h>
#ifndef WIN32_TYPES_H
#define WIN32_TYPES_H

#include <stdint.h>

#define CALLBACK __stdcall
#define WINAPI __stdcall
#define WINAPIV __cdecl

typedef void* HANDLE;
typedef void* HDC;
typedef void* HGLRC;
typedef void* HINSTANCE;
typedef void* HWND;
typedef void* HMODULE;
typedef void* HICON;
typedef void* HBRUSH;
typedef void* HCURSOR;
typedef void* HMENU;
typedef void* PVOID;
typedef void* LPVOID;
typedef void  VOID;

typedef intptr_t        LRESULT;
typedef intptr_t        LPARAM;
typedef uintptr_t       WPARAM;
typedef const char*     LPCSTR;
typedef char*           LPSTR;
typedef unsigned short ATOM;



typedef uint32_t    UINT;
typedef uint32_t    DWORD;
typedef uint16_t    WORD;
typedef uint8_t     BYTE;
typedef int         BOOL;
typedef size_t      SIZE_T;

typedef struct POINT {
    int x;
    int y;
} POINT;

typedef struct tagMSG {
    HWND   hwnd;
    UINT   message;
    WPARAM wParam;
    LPARAM lParam;
    DWORD  time;
    POINT  pt;
    DWORD  lPrivate;
} MSG, *PMSG, *NPMSG, *LPMSG;

typedef struct tagWNDCLASSA {
    UINT      style;
    PVOID   lpfnWndProc;
    int       cbClsExtra;
    int       cbWndExtra;
    HINSTANCE hInstance;
    HICON     hIcon;
    HCURSOR   hCursor;
    HBRUSH    hbrBackground;
    LPCSTR    lpszMenuName;
    LPCSTR    lpszClassName;
} WNDCLASSA, *PWNDCLASSA, *NPWNDCLASSA, *LPWNDCLASSA;

typedef struct tagPIXELFORMATDESCRIPTOR {
    WORD  nSize;
    WORD  nVersion;
    DWORD dwFlags;
    BYTE  iPixelType;
    BYTE  cColorBits;
    BYTE  cRedBits;
    BYTE  cRedShift;
    BYTE  cGreenBits;
    BYTE  cGreenShift;
    BYTE  cBlueBits;
    BYTE  cBlueShift;
    BYTE  cAlphaBits;
    BYTE  cAlphaShift;
    BYTE  cAccumBits;
    BYTE  cAccumRedBits;
    BYTE  cAccumGreenBits;
    BYTE  cAccumBlueBits;
    BYTE  cAccumAlphaBits;
    BYTE  cDepthBits;
    BYTE  cStencilBits;
    BYTE  cAuxBuffers;
    BYTE  iLayerType;
    BYTE  bReserved;
    DWORD dwLayerMask;
    DWORD dwVisibleMask;
    DWORD dwDamageMask;
} PIXELFORMATDESCRIPTOR, *PPIXELFORMATDESCRIPTOR, *LPPIXELFORMATDESCRIPTOR;



#endif //WIN32_TYPES_H
