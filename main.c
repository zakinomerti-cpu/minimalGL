#include <stdio.h>
#include "core/pVoidArray/pVoidArray.h"

int8_t testcallback(void* value, int index, void* args) {
    if (!value) {
        return -1;
    }

    int* val = (int*)value;
    if (*val == 5) {
        (*val) *= 2;
    }
    return 1;
}

int dmain(void) {
    printf("Hello, World1!\n");

    pVoidArray* array;
    pVoidArray_new(&array);

    int a = 5;
    int b = 6;

    array->ops->push(array, &a);
    array->ops->push(array, &b);

    array->ops->pop(array);
    array->ops->foreach(array, (pVoidArrayEachFn)testcallback, NULL);
    printf("%d\n", *(int*)array->ops->pop(array));

    return 0;
}
