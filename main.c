#include "core/renderer/mesh/mesh.h"
#include "core/window/window.h"
#include "core/win32/kernel32.h"

void app_entry() {
    window wnd = initWindow("title", 500, 500);
    mesh_t* mesh = NULL;
    mesh_new_hidden(&mesh, __FILE__, __LINE__, __func__);

    vertex_t* v = mesh->ops->vertex_new(mesh, -.9f, 0.9f, 0.0f);
    mesh->ops->vertex_new(mesh, -.9f, -.9f, 0.0f);
    mesh->ops->vertex_new(mesh, 0.9f, -.9f, 0.0f);
    while (!wnd.shouldClose) {
        updateWindow(&wnd);
        mesh->ops->draw(mesh);
    }

    ExitProcess(1);
}
