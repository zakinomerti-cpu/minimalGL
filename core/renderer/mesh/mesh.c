#include "mesh.h"
#include "../../win32/opengl32.h"
#include "../../memallocate/memallocate.h"
#include "../../win32/mystdlib.h"

static void draw(mesh_t* mesh) {
    glPushMatrix();
    glTranslatef(mesh->px, mesh->py, mesh->pz);
    glRotatef(mesh->rx,1,0,0);
    glRotatef(mesh->ry,0,1,0);
    glRotatef(mesh->rz,0,0,1);
    glScalef(mesh->sx,mesh->sy,mesh->sz);

    size_t vNum = 0;
    mesh->vertices->ops->size(mesh->vertices, &vNum);
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < (int)vNum; i++) {
        vertex_t* v = NULL;
        mesh->vertices->ops->get(mesh->vertices, &v, i);
        glVertex3f(v->x,v->y,v->z);
    }
    glEnd();
    glPopMatrix();
}

static vertex_t* vertex_new(mesh_t* mesh, float x, float y, float z) {
    const char* file = getFile(mesh);
    size_t line = getLine(mesh);
    const char* func = getFunc(mesh);

    vertex_t* v = memallocate_debug(sizeof(vertex_t), file, line, func);
    if (!v) return NULL;
    memset(v, 0, sizeof(vertex_t));
    v->x = x;
    v->y = y;
    v->z = z;
    mesh->vertices->ops->push(mesh->vertices, v);
    return v;
}

static void vertex_add(mesh_t* mesh, vertex_t* vertex) {
    const char* file = getFile(&mesh);
    size_t line = getLine(&mesh);
    const char* func = getFunc(&mesh);

    vertex_t* v = memallocate_debug(sizeof(vertex_t), file, line, func);
    memcpy(v, vertex, sizeof(vertex_t));
    mesh->vertices->ops->push(mesh->vertices, v);

}

static const meshInterface ops = {
    vertex_new, vertex_add, NULL, NULL, draw
};

int8_t mesh_new_hidden(mesh_t** mesh, const char* file, size_t line, const char* func) {
    *mesh = memallocate_debug(sizeof(mesh_t),
        file, line, func);
    (*mesh)->px = 0.0f; (*mesh)->py = 0.0f; (*mesh)->pz = 0.0f;
    (*mesh)->sx = 1.0f; (*mesh)->sy = 1.0f; (*mesh)->sz = 1.0f;
    (*mesh)->rx = 0.0f; (*mesh)->ry = 0.0f; (*mesh)->rz = 0.0f;
    int8_t res = vertex_container_new(&(*mesh)->vertices, file, line, func);
    if (res != PV_OUTCODE_OK) return res;
    (*mesh)->ops = &ops;
    return PV_OUTCODE_OK;
}