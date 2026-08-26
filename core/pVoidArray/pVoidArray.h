#ifndef pVoidArray_header
#define pVoidArray_header

#include <stdint.h>
#include <stddef.h>

typedef int8_t (*pVoidArrayEachFn)(void *value, size_t index, void *args);

struct pVoidArray;
typedef struct {
    int8_t (*push)(struct pVoidArray*, void*);
    void* (*pop)(struct pVoidArray*);

    void* (*get)(const struct pVoidArray*, size_t index);
    int8_t (*set)(struct pVoidArray*, void*, size_t index);
    void* (*last)(const struct pVoidArray*);

    size_t (*size)(const struct pVoidArray*);
    size_t (*capacity)(const struct pVoidArray*);

    int8_t (*reserve)(struct pVoidArray*, size_t size);
    void* (*remove)(struct pVoidArray*, size_t index); //set to NULL
    int8_t (*clear)(struct pVoidArray*);

    int8_t (*foreach)(struct pVoidArray*, pVoidArrayEachFn f, void* args);
} pVoidArrayInterface;

typedef struct pVoidArray {
    size_t size;
    size_t capacity;
    void** array;
    const pVoidArrayInterface* ops;
} pVoidArray;

int8_t pVoidArray_new_hidden(pVoidArray** array,
    const char* file, size_t line, const char* func);

#define pVoidArray_new(array) pVoidArray_new_hidden(array, __FILE__, __LINE__, __func__)

int8_t pVoidArray_delete(pVoidArray** array);

#endif