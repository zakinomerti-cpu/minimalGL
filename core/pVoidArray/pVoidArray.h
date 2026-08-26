#ifndef pVoidArray_header
#define pVoidArray_header

#include <stdint.h>
#include <stddef.h>

#define PV_DECLARE(name, owner, callback, type)	\
	typedef struct name { \
		int8_t (*push)(owner*, type); \
		type (*pop)(owner*); \
		type (*get)(const owner*, size_t index); \
		int8_t (*set)(owner*, type, size_t index); \
		type (*last)(const owner*); \
		size_t (*size)(const owner*); \
		size_t (*capacity)(const owner*); \
		int8_t (*reserve)(owner*, size_t size); \
		type (*remove)(owner*, size_t index); \
		int8_t (*clear)(owner*); \
		int8_t (*foreach)(owner* array, callback c, void* args); \
	} name;

#define PV_push(owner, type) \
	static int8_t push(owner* array, type* element) { \
		if (!array) return -1; \
		if (array->capacity <= array->size) { \
			size_t nCap = array->capacity == 0 ? 4 : array->capacity * 2; \
			type** tmp = (type**)realloc(array->array, nCap * sizeof(void*)); \
			if (!tmp) return -2; \
			array->capacity = nCap; \
			array->array = tmp; \
		} \
		array->array[array->size] = element; \
		array->size+=1; \
		return 0; \
	}
#define PV_pop(owner, type) \
	static type* pop(owner* array) { \
		if (!array) { \
			return NULL; \
		} \
		if (!array->size) { \
			return NULL; \
		} \
		type* out = last(array); \
		array->size-=1; \
		return out; \
 	}

#define PV_get(owner, type) \
	static type* get(const owner* array, size_t index) { \
		if (!array) { \
			return NULL; \
		} \
		if (!array->size) { \
			return NULL; \
		} \
		if (index >= array->size) { \
			return NULL; \
		} \
		return array->array[index]; \
	}
#define PV_set(owner, index, value)
#define PV_last(owner)
#define PV_size(owner)
#define PV_capacity(owner)
#define PV_reserve(owner, size)
#define PV_remove(owner, index)
#define PV_clear(owner)
#define PV_foreach(owner, callback, index)


typedef int8_t (*pVoidArrayEachFn)(void *value, size_t index, void *args);

struct pVoidArray;
struct pVoidArrayInterface;
PV_DECLARE(pVoidArrayInterface, struct pVoidArray, pVoidArrayEachFn, void*);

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