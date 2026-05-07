#include <windows.h>
#include <windowsx.h>
#include <cstdint>
#include <iostream>

#include "app.h"
#include "config.h"

uint32_t framebuffer[config::WIDTH * config::HEIGHT];

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
        case WM_KEYDOWN:
            app::onKeyDown((int)wParam);
            std::cout << "Keydown" << wParam;
            return 0;

        case WM_KEYUP:
            app::onKeyUp((int)wParam);
            return 0;

        case WM_MOUSEMOVE:
        {
            static int lastX = 0, lastY = 0;
            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);

            app::onMouseMove(x - lastX, y - lastY);

            lastX = x;
            lastY = y;
            return 0;
        }

        case WM_LBUTTONDOWN:
            app::onMouseGrab(true);
            return 0;

        case WM_LBUTTONUP:
            app::onMouseGrab(false);
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int main() {
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = "SoftRendererWindow";
    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0,
        "SoftRendererWindow",
        "Software Renderer",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT,
        config::WIDTH, config::HEIGHT,
        nullptr, nullptr,
        wc.hInstance,
        nullptr
    );
    SetFocus(hwnd);

    // Setup framebuffer format
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = config::WIDTH;
    bmi.bmiHeader.biHeight = -config::HEIGHT; // top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    app::load();

    MSG msg = {};
    while (true){
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)){
            if (msg.message == WM_QUIT)return 0;

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        app::update();
        app::render(framebuffer);

        HDC hdc = GetDC(hwnd);
        StretchDIBits(
            hdc,
            0, 0, config::WIDTH, config::HEIGHT,
            0, 0, config::WIDTH, config::HEIGHT,
            framebuffer,
            &bmi,
            DIB_RGB_COLORS,
            SRCCOPY
        );
        ReleaseDC(hwnd, hdc);
    }
}
