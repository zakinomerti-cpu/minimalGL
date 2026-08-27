#ifndef pVoidArray_header
#define pVoidArray_header

#include <stdint.h>
#include <stddef.h>

typedef int8_t (*pVoidArrayEachFn)(void *value, size_t index, void *args);

#define PV_DECLARE_INTERFACE(name, owner, callback, type)	\
	typedef struct name { \
		int8_t (*push)(owner*, type*); \
		type* (*pop)(owner*); \
		type* (*get)(const owner*, size_t index); \
		int8_t (*set)(owner*, type*, size_t index); \
		type* (*last)(const owner*); \
		size_t (*size)(const owner*); \
		size_t (*capacity)(const owner*); \
		int8_t (*reserve)(owner*, size_t size); \
		type* (*remove)(owner*, size_t index); \
		int8_t (*clear)(owner*); \
		int8_t (*foreach)(owner* array, callback c, void* args); \
	} name;

#define PV_push(owner, pVoidArr, type) \
	static int8_t (owner##_push)(owner* self, type* data) { \
		if(!self || !self->pVoidArr) return -1; \
		if(!self->pVoidArr->ops) return -1; \
		if(!self->pVoidArr->ops->push) return -1; \
		return self->pVoidArr->ops->push(self->pVoidArr, data); \
	}


#define PV_pop(owner, pVoidArr, type) \
	static type* (owner##_pop)(owner* self) { \
		if(!self || !self->pVoidArr) return NULL; \
		if(!self->pVoidArr->ops) return NULL; \
		if(!self->pVoidArr->ops->pop) return NULL; \
		return self->pVoidArr->ops->pop(self->pVoidArr); \
 	}

#define PV_get(owner, pVoidArr, type) \
	static type* (owner##_get)(const owner* self, size_t index) { \
		if(!self || !self->pVoidArr) return NULL; \
		if(!self->pVoidArr->ops) return NULL; \
		if(!self->pVoidArr->ops->get) return NULL; \
		return self->pVoidArr->ops->get(self->pVoidArr, index); \
	}
#define PV_set(owner, pVoidArr, type) \
	static int8_t (owner##_set)(owner* self, type* data, size_t index) { \
		if(!self || !self->pVoidArr) return -1; \
		if(!self->pVoidArr->ops) return -1; \
		if(!self->pVoidArr->ops->set) return -1; \
		return self->pVoidArr->ops->set(self->pVoidArr, (void*)data, index); \
	}
#define PV_last(owner, pVoidArr, type) \
	static type* (owner##_last)(const owner* self) { \
		if(!self || !self->pVoidArr) return NULL; \
		if(!self->pVoidArr->ops) return NULL; \
		if(!self->pVoidArr->ops->last) return NULL; \
		return self->pVoidArr->ops->last(self->pVoidArr); \
	}
#define PV_size(owner, pVoidArr) \
	static size_t (owner##_size)(const owner* self) { \
		if(!self || !self->pVoidArr) return 0; \
		if(!self->pVoidArr->ops) return 0; \
		if(!self->pVoidArr->ops->size) return 0; \
		return self->pVoidArr->ops->size(self->pVoidArr); \
	}
#define PV_capacity(owner, pVoidArr) \
	static size_t (owner##_capacity)(const owner* self) { \
		if(!self || !self->pVoidArr) return 0; \
		if(!self->pVoidArr->ops) return 0; \
		if(!self->pVoidArr->ops->capacity) return 0; \
		return self->pVoidArr->ops->capacity(self->pVoidArr); \
	}
#define PV_reserve(owner, pVoidArr) \
	static int8_t (owner##_reserve)(owner* self, size_t capacity) { \
		if(!self || !self->pVoidArr) return -1; \
		if(!self->pVoidArr->ops) return -1; \
		if(!self->pVoidArr->ops->reserve) return -1; \
		return self->pVoidArr->ops->reserve(self->pVoidArr, capacity); \
}

#define PV_remove(owner, pVoidArr, type) \
	static type* (owner##_remove)(owner* self, size_t index) { \
		if(!self || !self->pVoidArr) return NULL; \
		if(!self->pVoidArr->ops) return NULL; \
		if(!self->pVoidArr->ops->remove) return NULL; \
		return self->pVoidArr->ops->remove(self->pVoidArr, index); \
	}
#define PV_clear(owner, pVoidArr) \
	static int8_t (owner##_clear)(owner* self) { \
		if(!self || !self->pVoidArr) return -1; \
		if(!self->pVoidArr->ops) return -1; \
		if(!self->pVoidArr->ops->clear) return -1; \
		return self->pVoidArr->ops->clear(self->pVoidArr); \
	}
#define PV_foreach(owner, pVoidArr) \
	static int8_t (owner##_foreach)(owner* array, pVoidArrayEachFn c, void* args) { \
		if(!array || !array->pVoidArr) return -1; \
		if(!array->pVoidArr->ops) return -1; \
		if(!array->pVoidArr->ops->foreach) return -1; \
		return array->pVoidArr->ops->foreach(array->pVoidArr, c, args); \
	}

struct pVoidArray;
struct pVoidArrayInterface;
PV_DECLARE_INTERFACE(pVoidArrayInterface, struct pVoidArray, pVoidArrayEachFn, void);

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