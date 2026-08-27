#ifndef MINIMALGL_LITECOMP_H
#define MINIMALGL_LITECOMP_H
#include <stdint.h>
#include "../pVoidArray/pVoidArray.h"

struct liteComp;
struct liteObj;
struct liteObjInterface;
typedef struct {
    int8_t (*create)(struct liteComp *comp, void* args);
    int8_t (*update)(struct liteComp *comp, void* args, double delta);
    int8_t (*destroy)(struct liteComp *comp);
} liteCompInterface;

typedef struct liteComp {
    const char* name;
    liteCompInterface* ops;
} liteComp;

PV_DECLARE_INTERFACE(liteObjInterface, struct liteObj, pVoidArrayEachFn, liteComp);

typedef struct liteObj {
    pVoidArray* array;
    const liteObjInterface* ops;
} liteObj;

#endif //MINIMALGL_LITECOMP_H
