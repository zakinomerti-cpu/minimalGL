//
// Created by xinitrix on 01.09.2026.
//

#ifndef MINIMALENGINE_MESH_H
#define MINIMALENGINE_MESH_H
#include <stddef.h>
#include <stdint.h>
#include "vertex.h"

struct mesh_t;

typedef struct {
    vertex_t*   (*vertex_new)(struct mesh_t*, float x, float y, float z);
    void        (*vertex_add)(struct mesh_t*, vertex_t* vertex);
    void        (*vertex_remove_by_index)(struct mesh_t*, size_t index);
    void        (*vertex_remove_by_coord)(struct mesh_t*, float x, float y, float z);
    void        (*draw)(struct mesh_t*);
} meshInterface;

typedef struct mesh_t {
    float px, py, pz;
    float sx, sy, sz;
    float rx, ry, rz;
    vertex_container* vertices;
    const meshInterface* ops;
} mesh_t;

int8_t mesh_new_hidden(
    mesh_t** mesh,
    const char* file,
    size_t lite,
    const char* func
);
void mesh_destroy(mesh_t *mesh);

#endif //MINIMALENGINE_MESH_H
