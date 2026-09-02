//
// Created by xinitrix on 02.09.2026.
//

#include <stddef.h>
#include <stdarg.h>
#include "mystdlib.h"
#include "kernel32.h"
#include "user32.h"

void* memset(void* dst, int value, size_t count) {
    unsigned char* p = (unsigned char*)dst;
    unsigned char byte = (unsigned char)value;

    while (count != 0) {
        *p++ = byte;
        --count;
    }

    return dst;
}

void* memcpy(void* dst, const void* src, size_t count) {
    unsigned char* pdist = (unsigned char*)dst;
    unsigned char* psrc = (unsigned char*)src;
    while (count != 0) {
        pdist[count] = psrc[count];
        --count;
    }
    return dst;
}

int console_printf(const char* format, ...) {
    char buffer[1024];
    HANDLE output;
    WORD written = 0;
    int length;
    va_list args;

    if (!format) {
        return -1;
    }

    output = GetStdHandle(STD_OUTPUT_HANDLE);
    if (output == 0) {
        return -1;
    }

    va_start(args, format);
    length = wsprintfA(buffer, format, args);
    va_end(args);

    if (length < 0 || length >= (int)sizeof(buffer)) {
        return -1;
    }

    if (length == 0) {
        return 0;
    }

    if (!WriteConsoleA(output, buffer, (DWORD)length, &written, 0)) {
        return -1;
    }

    return (int)written;
}