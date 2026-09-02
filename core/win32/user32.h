//
// Created by xinitrix on 02.09.2026.
//

#ifndef MINIMALGL_USER32_H
#define MINIMALGL_USER32_H
#include "winTypes.h"
__declspec(dllimport) int       WINAPIV wsprintfA(
        LPSTR  unnamedParam1,
        LPCSTR unnamedParam2,
        ...
);

__declspec(dllimport) void      WINAPI PostQuitMessage(
    int
);
__declspec(dllimport) LRESULT   WINAPI DefWindowProcA(
    HWND,
    UINT,
    WPARAM,
    LPARAM
);

__declspec(dllimport) BOOL      WINAPI PeekMessageA(
    LPMSG lpMsg,
    HWND  hWnd,
    UINT  wMsgFilterMin,
    UINT  wMsgFilterMax,
    UINT  wRemoveMsg
);
__declspec(dllimport) BOOL      WINAPI TranslateMessage(
    MSG *lpMsg
);
__declspec(dllimport) BOOL      WINAPI DispatchMessageA(
    const MSG *lpMsg
);

__declspec(dllimport) ATOM      WINAPI RegisterClassA(
    void*
);
__declspec(dllimport) HWND      WINAPI CreateWindowExA(
    DWORD     dwExStyle,
    LPCSTR    lpClassName,
    LPCSTR    lpWindowName,
    DWORD     dwStyle,
    int       X,
    int       Y,
    int       nWidth,
    int       nHeight,
    HWND      hWndParent,
    HMENU     hMenu,
    HINSTANCE hInstance,
    LPVOID    lpParam
);
__declspec(dllimport) HDC       WINAPI GetDC(
    HWND
);

#endif //MINIMALGL_USER32_H
