#ifndef memallocate_header
#define memallocate_header
#include <stddef.h>
#include "../win32/winTypes.h"
#include "../win32/kernel32.h"

#ifdef __DEBUG__

void* memallocate_debug
(
    size_t size,
    const char* file,
    size_t line,
    const char* func
);

void* memreallocate_debug
(
	void* ptr,
	size_t size,
	const char* file,
	size_t line,
	const char* func
);
const char* getFile(void* ptr);
size_t getLine(void* ptr);
const char* getFunc(void* ptr);

int memfree_debug(void* ptr);
void memcheck_dump_leaks(void);

#define memallocate(size) memallocate_debug \
( \
	size, \
	__FILE__, \
	__LINE__, \
	__func__ \
)

#define memreallocate(ptr, size) memreallocate_debug \
( \
	ptr, \
	size, \
	__FILE__, \
	__LINE__, \
	__func__ \
)

#define memfree(ptr) do { \
	int res = memfree_debug(ptr); \
	if (res == -2) { \
			/*assert(0);*/ \
		} \
} while(0)


#else /*__RELEASE__*/
/*
#include <stdlib.h>

#define memallocate(size) malloc(size)
#define memfree(ptr) free(ptr)
#define memcheck_dump_leaks() ((void)0)

*/
#endif
#endif