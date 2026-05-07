#ifndef RASTERIZER_APP_H
#define RASTERIZER_APP_H

#include <cstdint>

#include "camera.h"

class app {
public:
    static void onKeyDown(int key);
    static void onKeyUp(int key);
    static void onMouseMove(float dx, float dy);
    static void onMouseGrab(bool grabbed);

    static bool keyW;
    static bool keyS;
    static bool keyA;
    static bool keyD;
    static bool keySpace;
    static bool keyCtrl;
    static bool keyShift;

    static float mouseDeltaX;
    static float mouseDeltaY;
    static bool mouseGrabbed;

    static void load();
    static void update();
    static void render(uint32_t* framebuffer);
    static uint32_t random(uint32_t);

private:
    static uint32_t solvePixel(int x, int y);
};

#endif
