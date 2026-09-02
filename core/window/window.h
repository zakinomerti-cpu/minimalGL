#ifndef MINIMALENGINE_WINDOW_H
#define MINIMALENGINE_WINDOW_H

typedef struct clearColor_t {
    float r, g, b;
} clearColor_t;

typedef struct window {
    void* handle;
    const char* title;
    int width, height;
    int mouseX, mouseY;
    char pressedKeys[256];
    clearColor_t clearColor;
    int shouldClose;
    int clicked;
} window;

window initWindow(const char* title, int width, int height);
void updateWindow(window* w);
void destroyWindow(window** w);

#endif //MINIMALENGINE_WINDOW_H
