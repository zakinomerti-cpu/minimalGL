//
// Created by xinitrix on 02.09.2026.
//

#ifndef MINIMALGL_KERNEL32_H
#define MINIMALGL_KERNEL32_H
#include "winTypes.h"



#define STD_INPUT_HANDLE ((DWORD)-10)
#define STD_OUTPUT_HANDLE ((DWORD)-11)
#define STD_ERROR_HANDLE ((DWORD)-12)
__declspec(dllimport) HANDLE WINAPI GetStdHandle(
    DWORD nStdHandle
);
__declspec(dllexport) BOOL WINAPI WriteConsoleA(
    HANDLE  hConsoleOutput, /*GetStdHandle*/
    const void    *lpBuffer,
    DWORD   nNumberOfCharsToWrite,
    WORD* lpNumberOfCharsWritten,
    LPVOID  lpReserved /*allways NULL*/
);



#define HEAP_GENERATE_EXCEPTIONS    0x00000004
#define HEAP_NO_SERIALIZE           0x00000001 /* работа с потоками а не сериализация */
#define HEAP_ZERO_MEMORY            0x00000008
#define HEAP_REALLOC_IN_PLACE_ONLY 0x00000010 /*только для realloc */
__declspec(dllimport) HANDLE WINAPI GetProcessHeap();
__declspec(dllimport) LPVOID WINAPI HeapAlloc(
    HANDLE hHeap, /*GetProcessHeap*/
    DWORD  dwFlags,
    SIZE_T dwBytes
);
__declspec(dllimport) BOOL WINAPI HeapFree(
    HANDLE  hHeap, /*GetProcessHeap*/
    DWORD   dwFlags,
    LPVOID  lpMem
);
__declspec(dllimport) LPVOID WINAPI HeapReAlloc(
    HANDLE          hHeap, /*GetProcessHeap*/
    DWORD           dwFlags,
    LPVOID          lpMem,
    SIZE_T          dwBytes
);



__declspec(dllimport) VOID WINAPI ExitProcess(
    UINT uExitCode
);

__declspec(dllimport) HINSTANCE WINAPI GetModuleHandleA(
    const char*
);
#endif //MINIMALGL_KERNEL32_H
