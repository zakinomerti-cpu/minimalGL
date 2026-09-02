//
// Created by xinitrix on 02.09.2026.
//

#ifndef MINIMALGL_MYSTDLIB_H
#define MINIMALGL_MYSTDLIB_H

#include <stddef.h>

void* memset(void* dst, int value, size_t count);
void* memcpy(void* dst, const void* src, size_t count);

int console_printf(const char* format, ...);

#endif //MINIMALGL_MYSTDLIB_H
