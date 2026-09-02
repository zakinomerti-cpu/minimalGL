#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "../memallocate/memallocate.h"
#include "pVoidArray.h"

typedef struct IntArray IntArray;

PV_DECLARE_INTERFACE(IntArrayInterface, IntArray, pVoidArrayEachFn, int)
PV_DECLARE_CONTAINER(IntArray, IntArrayInterface, pVoidArr)

PV_REALIZE_INTERFACE(IntArray, pVoidArr, int)
PV_REALIZE_CONTAINER(
    IntArray,
    IntArrayInterface,
    pVoidArr,
    IntArray_new_hidden
)

#define IntArray_new(array) \
    IntArray_new_hidden((array), __FILE__, __LINE__, __func__)

static int *new_int(int value) {
    int *number = malloc(sizeof(*number));
    assert(number != NULL);
    *number = value;
    return number;
}

static int8_t sum_each(void *value, size_t index, void *args) {
    int *sum = args;
    int *number = value;

    if (!sum || !number) {
        return PV_OUTCODE_ARG_NULL;
    }

    printf("  [%zu] = %d\n", index, *number);
    *sum += *number;
    return PV_OUTCODE_OK;
}

static void destroy_int_array_values(IntArray *array) {
    if (!array || !array->pVoidArr) {
        return;
    }

    for (size_t i = 0; i < array->pVoidArr->size; ++i) {
        free(array->pVoidArr->array[i]);
        array->pVoidArr->array[i] = NULL;
    }
}

static void IntArray_delete(IntArray **array) {
    if (!array || !*array) {
        return;
    }

    destroy_int_array_values(*array);
    assert(pVoidArray_delete(&(*array)->pVoidArr) == PV_OUTCODE_OK);
    memfree(*array);
    *array = NULL;
}

int test(void) {
    IntArray *ints = NULL;
    int8_t outcode;
    size_t out_size = 0;
    size_t out_capacity = 0;
    int *out_value = NULL;

    puts("== create typed container ==");
    assert(IntArray_new(&ints) == PV_OUTCODE_OK);
    assert(ints != NULL);
    assert(ints->pVoidArr != NULL);
    assert(ints->ops != NULL);

    puts("== initial state ==");
    assert(ints->ops->size(ints, &out_size) == PV_OUTCODE_OK);
    assert(out_size == 0);
    assert(ints->ops->capacity(ints, &out_capacity) == PV_OUTCODE_OK);
    assert(out_capacity == 0);
    assert(ints->ops->get(ints, &out_value, 0) == PV_OUTCODE_EMPTY_ARR);
    assert(ints->ops->pop(ints, &out_value) == PV_OUTCODE_EMPTY_ARR);
    assert(ints->ops->last(ints, &out_value) == PV_OUTCODE_EMPTY_ARR);

    puts("== reserve through typed ops ==");
    assert(ints->ops->reserve(ints, 8) == PV_OUTCODE_OK);
    assert(ints->ops->capacity(ints, &out_capacity) == PV_OUTCODE_OK);
    assert(out_capacity >= 8);
    assert(ints->ops->reserve(ints, 4) == PV_OUTCODE_OK);

    int *a = new_int(10);
    int *b = new_int(20);
    int *c = new_int(30);
    int *replacement = new_int(99);

    puts("== push through wrapper functions ==");
    assert(IntArray_push(ints, a) == PV_OUTCODE_OK);
    assert(IntArray_push(ints, b) == PV_OUTCODE_OK);
    assert(IntArray_push(ints, c) == PV_OUTCODE_OK);

    assert(IntArray_size(ints, &out_size) == PV_OUTCODE_OK);
    assert(out_size == 3);
    assert(IntArray_get(ints, &out_value, 0) == PV_OUTCODE_OK);
    assert(out_value == a && *out_value == 10);
    assert(IntArray_get(ints, &out_value, 1) == PV_OUTCODE_OK);
    assert(out_value == b && *out_value == 20);
    assert(IntArray_get(ints, &out_value, 2) == PV_OUTCODE_OK);
    assert(out_value == c && *out_value == 30);
    assert(IntArray_get(ints, &out_value, 3) == PV_OUTCODE_INVALID_INPUT_INDEX);

    puts("== set and last ==");
    assert(IntArray_set(ints, replacement, 1) == PV_OUTCODE_OK);
    free(b);
    b = NULL;
    assert(IntArray_last(ints, &out_value) == PV_OUTCODE_OK);
    assert(out_value == c && *out_value == 30);
    assert(IntArray_get(ints, &out_value, 1) == PV_OUTCODE_OK);
    assert(out_value == replacement && *out_value == 99);

    puts("== foreach ==");
    int sum = 0;
    assert(IntArray_foreach(ints, sum_each, &sum) == PV_OUTCODE_OK);
    assert(sum == 139);

    puts("== remove ==");
    int *removed = NULL;
    assert(IntArray_remove(ints, &removed, 1) == PV_OUTCODE_OK);
    assert(removed == replacement);
    assert(*removed == 99);
    free(removed);
    replacement = NULL;

    assert(IntArray_size(ints, &out_size) == PV_OUTCODE_OK);
    assert(out_size == 2);
    assert(IntArray_get(ints, &out_value, 0) == PV_OUTCODE_OK);
    assert(out_value == a);
    assert(IntArray_get(ints, &out_value, 1) == PV_OUTCODE_OK);
    assert(out_value == c);

    puts("== pop ==");
    int *popped = NULL;
    assert(IntArray_pop(ints, &popped) == PV_OUTCODE_OK);
    assert(popped == c);
    assert(*popped == 30);
    free(popped);
    c = NULL;

    assert(IntArray_size(ints, &out_size) == PV_OUTCODE_OK);
    assert(out_size == 1);

    puts("== clear ==");
    assert(IntArray_clear(ints) == PV_OUTCODE_OK);
    assert(IntArray_size(ints, &out_size) == PV_OUTCODE_OK);
    assert(out_size == 0);
    assert(IntArray_clear(ints) == PV_OUTCODE_EMPTY_ARR);

    puts("== null element ==");
    assert(IntArray_push(ints, NULL) == PV_OUTCODE_OK);
    out_value = (int *)0x1;
    assert(IntArray_get(ints, &out_value, 0) == PV_OUTCODE_OK);
    assert(out_value == NULL);
    assert(IntArray_clear(ints) == PV_OUTCODE_OK);

    puts("== invalid arguments ==");
    assert(IntArray_push(NULL, a) == PV_OUTCODE_ARG_NULL);
    assert(IntArray_get(NULL, &out_value, 0) == PV_OUTCODE_ARG_NULL);
    assert(IntArray_get(ints, NULL, 0) == PV_OUTCODE_ARG_NULL);
    assert(IntArray_pop(NULL, &out_value) == PV_OUTCODE_ARG_NULL);
    assert(IntArray_pop(ints, NULL) == PV_OUTCODE_ARG_NULL);
    assert(IntArray_last(NULL, &out_value) == PV_OUTCODE_ARG_NULL);
    assert(IntArray_last(ints, NULL) == PV_OUTCODE_ARG_NULL);
    assert(IntArray_size(NULL, &out_size) == PV_OUTCODE_ARG_NULL);
    assert(IntArray_size(ints, NULL) == PV_OUTCODE_ARG_NULL);
    assert(IntArray_capacity(NULL, &out_capacity) == PV_OUTCODE_ARG_NULL);
    assert(IntArray_capacity(ints, NULL) == PV_OUTCODE_ARG_NULL);
    assert(IntArray_foreach(NULL, sum_each, &sum) == PV_OUTCODE_ARG_NULL);

    IntArray_delete(&ints);
    assert(ints == NULL);

    outcode = pVoidArray_delete(NULL);
    assert(outcode == PV_OUTCODE_ARG_NULL);

    memcheck_dump_leaks();
    puts("All typed pVoidArray tests passed.");
    return 0;
}
