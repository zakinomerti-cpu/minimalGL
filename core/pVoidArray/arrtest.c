#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "../memallocate/memallocate.h"

#include "pVoidArray.h"

typedef struct IntArray {
    pVoidArray *pVoidArr;
} IntArray;

PV_push(IntArray, pVoidArr, int)
PV_pop(IntArray, pVoidArr, int)
PV_get(IntArray, pVoidArr, int)
PV_set(IntArray, pVoidArr, int)
PV_last(IntArray, pVoidArr, int)
PV_size(IntArray, pVoidArr)
PV_capacity(IntArray, pVoidArr)
PV_reserve(IntArray, pVoidArr)
PV_remove(IntArray, pVoidArr, int)
PV_clear(IntArray, pVoidArr)
PV_foreach(IntArray, pVoidArr)

static int8_t sum_each(void *value, size_t index, void *args) {
    int *sum = args;
    int *number = value;

    printf("  [%zu] = %d\n", index, *number);
    *sum += *number;
    return 0;
}

static void destroy_values(pVoidArray *array) {
    if (array == NULL) return;

    for (size_t i = 0; i < array->size; ++i) {
        free(array->array[i]);
        array->array[i] = NULL;
    }
}

int main(void) {
    IntArray ints = {0};

    assert(pVoidArray_new(&ints.pVoidArr) == 0);
    assert(ints.pVoidArr != NULL);
    assert(ints.pVoidArr->ops != NULL);

    puts("== initial ==");
    assert(IntArray_size(&ints) == 0);
    assert(IntArray_capacity(&ints) == 0);
    assert(IntArray_get(&ints, 0) == NULL);
    assert(IntArray_pop(&ints) == NULL);
    assert(IntArray_last(&ints) == NULL);

    puts("== test1 ==");
    assert(IntArray_reserve(&ints, 8) == 0);
    assert(IntArray_capacity(&ints) >= 8);

    int *a = malloc(sizeof *a);
    int *b = malloc(sizeof *b);
    int *c = malloc(sizeof *c);
    int *replacement = malloc(sizeof *replacement);
    assert(a && b && c && replacement);

    *a = 10;
    *b = 20;
    *c = 30;
    *replacement = 99;

    puts("== push ==");
    assert(IntArray_push(&ints, a) == 0);
    assert(IntArray_push(&ints, b) == 0);
    assert(IntArray_push(&ints, c) == 0);
    printf("%llu\n", IntArray_size(&ints));
    assert(IntArray_size(&ints) == 3);
    assert(*IntArray_get(&ints, 0) == 10);
    assert(*IntArray_get(&ints, 1) == 20);
    assert(*IntArray_get(&ints, 2) == 30);
    assert(IntArray_get(&ints, 3) == NULL);
    assert(*IntArray_last(&ints) == 30);

    puts("== set ==");
    int *old = IntArray_get(&ints, 1);
    assert(IntArray_set(&ints, replacement, 1) == 0);
    assert(*IntArray_get(&ints, 1) == 99);
    free(old);

    puts("== foreach ==");
    int sum = 0;
    assert(IntArray_foreach(&ints, sum_each, &sum) == 0);
    assert(sum == 139);

    puts("== remove ==");
    int *removed = IntArray_remove(&ints, 1);
    assert(removed == replacement);
    assert(*removed == 99);
    free(removed);
    //assert(IntArray_size(&ints) == 2);
    assert(*IntArray_get(&ints, 0) == 10);
    assert(*IntArray_get(&ints, 1) == 30);

    puts("== pop ==");
    int *popped = IntArray_pop(&ints);
    assert(popped == c);
    assert(*popped == 30);
    free(popped);
    assert(IntArray_size(&ints) == 1);
    assert(*IntArray_last(&ints) == 10);

    puts("== clear ==");
    assert(IntArray_clear(&ints) == 0);
    assert(IntArray_size(&ints) == 0);
    assert(IntArray_get(&ints, 0) == NULL);

    puts("== invalid owner ==");
    assert(IntArray_push(NULL, a) == -1);
    assert(IntArray_get(NULL, 0) == NULL);
    assert(IntArray_size(NULL) == 0);
    assert(IntArray_clear(NULL) == -1);

    destroy_values(ints.pVoidArr);
    assert(pVoidArray_delete(&ints.pVoidArr) == 0);
    assert(ints.pVoidArr == NULL);

    memcheck_dump_leaks();

    puts("All pVoidArray tests passed.");
    return 0;
}
