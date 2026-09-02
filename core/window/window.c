#include "window.h"
#include "../win32/winTypes.h"
#include "../win32/user32.h"
#include "../win32/kernel32.h"
#include "../win32/gdi32.h"
#include "../win32/opengl32.h"
#include "../win32/winConst.h"
#include "../win32/mystdlib.h"

static void* g_hDc;
static window* g_hWindow;

static LRESULT CALLBACK wndproc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_DESTROY:
            PostQuitMessage(0);
            g_hWindow->shouldClose = 1;
            return 0;
        case WM_SIZE:
            g_hWindow->width = LOWORD(lp);
            g_hWindow->height = HIWORD(lp);
            glViewport(0, 0, g_hWindow->width, g_hWindow->height);
            return 0;
        case WM_KEYDOWN:
            g_hWindow->pressedKeys[wp] = 1;
            return 0;
        case WM_MOUSEMOVE:
            g_hWindow->mouseY = (int)LOWORD(lp);
            g_hWindow->mouseY = (int)HIWORD(lp);
            return 0;
        case WM_LBUTTONDOWN:
            g_hWindow->clicked = 1;
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

window initWindow(const char* title, int w, int h) {
    window win = {0};
    g_hWindow = &win;
    win.title = title;
    win.width = w;
    win.height = h;

    win.clearColor.r = 0.36f;
    win.clearColor.g = 0.36f;
    win.clearColor.b = 0.56f;

    WNDCLASSA wc = {0};
    wc.hInstance = GetModuleHandleA(0);
    wc.lpszClassName = win.title;
    wc.lpfnWndProc = wndproc;

    if (!RegisterClassA(&wc)) {
        return (window){0};
    }

    HWND hwnd = CreateWindowExA(0,win.title, title,
        WS_VISIBLE | WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        w, h,
        NULL, NULL, NULL, NULL);

    HDC hdc = GetDC(hwnd);
    PIXELFORMATDESCRIPTOR pfd = {0};
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    int pf = ChoosePixelFormat(hdc, &pfd);
    DescribePixelFormat(hdc, pf, sizeof(pfd), &pfd);
    SetPixelFormat(hdc, pf, &pfd);
    HGLRC rc = wglCreateContext(hdc);
    wglMakeCurrent(hdc, rc);
    g_hDc = hdc;


    win.handle = (void*)hwnd;
    return win;
}

void updateWindow(window* win) {
    MSG msg;
    g_hWindow = win;
    memset(win->pressedKeys, 0, 256);
    g_hWindow->clicked = 0;
    while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    SwapBuffers(g_hDc);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(win->clearColor.r, win->clearColor.b, win->clearColor.b, 1.0f);
}

void destroyWindow(window** win) {

}
