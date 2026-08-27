#include "pVoidArray.h"
#include "../memallocate/memallocate.h"

static int8_t push(pVoidArray* array, void* element) {
    if (!array) return -1;
    if (array->capacity <= array->size) {
        size_t nCap = array->capacity == 0 ? 4 : array->capacity * 2;
        void** tmp = memreallocate(array->array, nCap * sizeof(void*));
        if (!tmp) return -2;
        array->capacity = nCap;
        array->array = tmp;
    }
    array->array[array->size] = element;
    array->size+=1;
    return 0;
}

static void* last(const pVoidArray* array) {
    if (!array) {
        return NULL;
    }
    if (!array->size) {
        return NULL;
    }
    return array->array[array->size-1];
}

static void* pop(pVoidArray* array) {
    if (!array) {
        return NULL;
    }
    if (!array->size) {
        return NULL;
    }
    void* out = last(array);
    array->size-=1;
    return out;
}
static void* get(const pVoidArray* array, size_t index) { \
    if (!array) {
        return NULL;
    }
    if (!array->size) {
        return NULL;
    }
    if (index >= array->size) {
        return NULL;
    }
    return array->array[index];
}

static int8_t set(pVoidArray* array, void* element, size_t index) {
    if (!array) {
        return -1;
    }
    if (!array->size) {
        return -1;
    }
    if (index >= array->size) {
        return -1;
    }
    array->array[index] = element;
    return 0;
}

static size_t size(const pVoidArray* array) {
    if (!array) {
        return 0;
    }
    if (!array->size) {
        return 0;
    }

    return array->size;
}

static size_t capacity(const pVoidArray* array) {
    if (!array) {
        return 0;
    }
    if (!array->capacity) {
        return 0;
    }
    return array->capacity;
}

static int8_t reserve(pVoidArray* array, size_t capacity) {
    if (!array) {
        return -1;
    }
    if (!capacity) {
        return -1;
    }
    for (size_t i = 0; i < capacity; i+=1) {
        push(array, NULL);
    }
    array->size -= capacity;
    return 0;
}

static void* premove(pVoidArray* array, size_t index) {
    if (!array) {
        return NULL;
    }
    if (!array->size) {
        return NULL;
    }
    if (index >= array->size) {
        return NULL;
    }

    void* out = array->array[index];
    for (size_t i = index; i < array->size-1; i+=1) {
        array->array[i] = array->array[i+1];
    }
    array->size-=1;
    return out;
}

static int8_t clear(pVoidArray* array) {
    if (!array) {
        return -1;
    }
    if (!array->size) {
        return -1;
    }
    array->size = 0;
    return 0;
}

static int8_t for_each(pVoidArray* array, pVoidArrayEachFn f, void* args) {
    if (!array) {
        return -1;
    }
    if (!array->size) {
        return -1;
    }
    for (size_t i = 0; i < array->size; i+=1) {
        void* value = array->array[i];
        f(value, i, args);
    }

    return 0;
}

static const pVoidArrayInterface interface = {
    push, pop, get, set, last, size, capacity, reserve, premove, clear, for_each
};

int8_t pVoidArray_new_hidden(pVoidArray** array,
    const char* file, size_t line, const char* func) {

    (*array) = (pVoidArray*) memallocate_debug(
        sizeof(pVoidArray), file, line, func);

    if (!*array) {
        return -1;
    }

    (*array)->array = memallocate_debug(
        sizeof(void*), file, line, func
    );
    (*array)->size = 0;
    (*array)->capacity = 0;
    (*array)->ops = &interface;
    return 0;
}

int8_t pVoidArray_delete(pVoidArray** array) {
    if (!array) {
        return -1;
    }
    if (!(*array)->capacity) {
        return -1;
    }
    memfree((*array)->array);
    memfree(*array);
    *array = NULL;
    return 0;
}
