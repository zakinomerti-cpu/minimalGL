//
// Created by xinitrix on 02.09.2026.
//

#ifndef MINIMALGL_VERTEX_H
#define MINIMALGL_VERTEX_H
#include "../../pVoidArray/pVoidArray.h"

typedef struct vertex {
    float x, y, z;
    float r, g, b, a;
    float tu, tv;
    float nx, ny, nz;
} vertex_t;

PV_DECLARE_INTERFACE(vertex_container_interface, vertex_container, vertex_t)
PV_DECLARE_CONTAINER(vertex_container, vertex_container_new, vertex_container_interface, arr)

#endif //MINIMALGL_VERTEX_H
